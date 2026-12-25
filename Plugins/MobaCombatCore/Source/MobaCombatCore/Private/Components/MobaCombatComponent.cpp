#include "Components/MobaCombatComponent.h"

#include "MobaCombatCommand.h"
#include "MobaCombatCore.h"
#include "MobaCombatTags.h"
#include "Adapters/MobaCombatCharacterLocomotionPort.h"
#include "GameFramework/Pawn.h"
#include "Ports/MobaCombatActionPort.h"
#include "Ports/MobaCombatTargetingPort.h"

UMobaCombatComponent::UMobaCombatComponent()
{
	SetIsReplicatedByDefault(true);
	PrimaryComponentTick.bCanEverTick = true;
	
	StateMachine.SetEvaluationCallback([this] (const FMobaCombatEvent_Locomotion& Event)
	{
		HandleStateMachineEventCallback(Event);
	});
}

void UMobaCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (StateMachine.GetLocomotionPort())
	{
		return;
	}
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}
	
	if (UMobaCombatCharacterLocomotionPort* LocomotionPort = Owner->FindComponentByClass<UMobaCombatCharacterLocomotionPort>())
	{
		SetLocomotionPort(LocomotionPort);
	}
	else
	{
		UE_LOG(LogMobaCombatCore, Warning, TEXT("[UMobaCombatComponent::BeginPlay] 未找到默认移动端口; 如使用自定义端口, 请调用 SetLocomotionPort"));
	}
}

void UMobaCombatComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}
	
	if (StateMachine.GetCurrentStateTag() == MobaCombatTags::State::Action)
	{
		AccumulativeTime = 0.f;
		return;
	}
	
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	if (Intent.Type != MobaCombatTags::Intent::AttackTarget)
	{
		AccumulativeTime = 0.f;
		return;
	}
	
	if (Intent.IsValid())
	{
		const FVector TargetLocation = Intent.Target.Get()->GetActorLocation();
		if (const float Distance = (TargetLocation - CachedTargetLocation).Size2D();
			Distance <= DefaultThresholdDistance)
		{
			return;
		}
	}
	
	if (Intent.Type == MobaCombatTags::Intent::AttackTarget)
	{
		AccumulativeTime += DeltaTime;
		
		if (AccumulativeTime >= DefaultRefreshAttackTargetPeriod)
		{
			AccumulativeTime = 0.f;
			EvaluatePlannedTransition(nullptr);
		}
	}
}

FMobaCombatSubmitResult UMobaCombatComponent::SubmitCommandWithAuthority(const FMobaCombatCommand& Command)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return FMobaCombatSubmitResult::MakeRejected(MobaCombatTags::Reason::NotAuthority);
	}
	
	if (Command.Type == MobaCombatTags::Command::Move)
	{
		if (Command.Location.ContainsNaN())
		{
			return FMobaCombatSubmitResult::MakeRejected(MobaCombatTags::Reason::InvalidCommand);
		}
		
		IntentStore.SetIntent(FMobaCombatIntent::MoveToLocation(Command.Location));
		EvaluatePlannedTransition(nullptr);
		
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == MobaCombatTags::Command::Stop)
	{
		IntentStore.ClearIntent();
		EvaluatePlannedTransition(nullptr);
		
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == MobaCombatTags::Command::Attack)
	{
		if (Command.Target.IsValid())
		{
			AccumulativeTime = 0.f;
			IntentStore.SetIntent(FMobaCombatIntent::AttackTarget(Command.Target.Get()));
			EvaluatePlannedTransition(nullptr);
			return FMobaCombatSubmitResult::MakeAccepted();
		}
		
		return FMobaCombatSubmitResult::MakeRejected(MobaCombatTags::Reason::InvalidTarget);
	}
	
	return FMobaCombatSubmitResult::MakeRejected(MobaCombatTags::Reason::InvalidCommand);
}

FMobaCombatSnapshot UMobaCombatComponent::GetSnapshot() const
{
	FMobaCombatSnapshot Snapshot;
	
	Snapshot.StateTag = StateMachine.GetCurrentStateTag();
	Snapshot.Intent = IntentStore.GetIntent();
	
	return Snapshot;
}

void UMobaCombatComponent::SetLocomotionPort(IMobaCombatPort_Locomotion* InPort)
{
	StateMachine.SetLocomotionPort(InPort);
}

void UMobaCombatComponent::SetTargetingPort(IMobaCombatPort_Targeting* InPort)
{
	if (!InPort || TargetingPort == InPort)
	{
		return;
	}
	
	TargetingPort = InPort;
}

void UMobaCombatComponent::AddActionPort(TScriptInterface<IMobaCombatPort_Action> Action)
{
	UE_LOG(LogTemp, Warning, TEXT("[UMobaCombatComponent::AddActionPort] Success In Add"));
	
	if (!Action || !CombatTagIsValid(Action->GetActionType()))
	{
		return;
	}
	
	ActionMap.Emplace(Action->GetActionType(), Action);
}

void UMobaCombatComponent::SetNormalAttackType(const FGameplayTag& Type)
{
	if (!CombatTagIsValid(Type))
	{
		return;
	}
	
	NormalAttackType = Type;
	
	BindNormalAttackEvent();
}

void UMobaCombatComponent::RequestMoveTo(const FVector& Location)
{
	if (!GetOwner())
	{
		return;
	}
	
	if (GetOwner()->HasAuthority()) // 服务器端直接调用
	{
		SubmitMoveToOnAuthority(Location);
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		Pawn && Pawn->IsLocallyControlled()) // 客户端进行 RPC 调用
	{
		Server_RequestMoveTo(Location);
	}
}

void UMobaCombatComponent::RequestStop()
{
	if (!GetOwner())
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitStopOnAuthority();
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestStop();
	}
}

void UMobaCombatComponent::RequestAttackTarget(AActor* Target)
{
	if (!GetOwner() || !IsValid(Target))
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitAttackOnAuthority(Target);
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestAttack(Target);
	}
}

void UMobaCombatComponent::EvaluatePlannedTransition(const FMobaCombatEvent_Locomotion* Event)
{
	const auto& [DesiredState, MoveDestination, bHasMoveDestination] = Planner.DecideNextState(
		StateMachine.GetCurrentStateTag(), 
		IntentStore, 
		Event, 
		TargetingPort);
	
	if (!CombatTagIsValid(DesiredState))
	{
		return;
	}
	
	FMobaCombatStateTransitionRequest Request;
	Request.StateTag = DesiredState;
	
	if (DesiredState == MobaCombatTags::State::Locomotion && bHasMoveDestination)
	{
		Request.LocomotionRequest.Destination = MoveDestination;
		Request.LocomotionRequest.AcceptanceRadius = DefaultMoveAcceptanceRadius;
	}
	
	if (DesiredState == MobaCombatTags::State::Action && 
		IntentStore.GetIntent().Type == MobaCombatTags::Intent::AttackTarget)
	{
		if (CombatTagIsValid(NormalAttackType) && ActionMap.Contains(NormalAttackType))
		{
			FMobaCombatRequest_Action ActionRequest;
			ActionRequest.ActionType = MobaCombatTags::Action::NormalAttack;
			ActionRequest.Instigator = GetOwner();
			ActionRequest.Target = IntentStore.GetIntent().Target;
			
			TryActiveNormalAttack(ActionRequest);
			
			Request.ActionRequest = ActionRequest;
		}
	}
	
	CacheLocation();
	const bool bWasLocomotion = StateMachine.IsInLocomotion();
	if (!StateMachine.RequestTransition(Request))
	{
		return;
	}
	
	const bool bIsLocomotion = StateMachine.IsInLocomotion();
	const APawn* Pawn = Cast<APawn>(GetOwner());
	if (const bool bIsRemotePlayer = Pawn && Pawn->IsPlayerControlled() && !Pawn->IsLocallyControlled();
		!bIsRemotePlayer)
	{
		return;
	}
	
	if (bIsLocomotion)
	{
		Client_StartPredictedMove(MoveDestination, DefaultMoveAcceptanceRadius);
	}
	else if (bWasLocomotion)
	{
		Client_StopPredictedMove();	
	}
}

void UMobaCombatComponent::Server_RequestAttack_Implementation(AActor* Target)
{
	if (!IsValid(Target))
	{
#ifdef WITH_EDITOR
		UE_LOG(LogMobaCombatCore, Warning, TEXT("[UMobaCombatComponent::Server_RequestAttack] 目标无效"));
#endif
		return;
	}
	
	SubmitAttackOnAuthority(Target);
}

void UMobaCombatComponent::Server_RequestStop_Implementation()
{
	SubmitStopOnAuthority();
}

void UMobaCombatComponent::Server_RequestMoveTo_Implementation(const FVector& Location)
{
	SubmitMoveToOnAuthority(Location);
}

void UMobaCombatComponent::Client_StartPredictedMove_Implementation(const FVector& Location, float AcceptanceRadius, float WaypointRadius)
{
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		!Pawn || !Pawn->IsLocallyControlled())
	{
		return;
	}
	
	if (IMobaCombatPort_Locomotion* Port = StateMachine.GetLocomotionPort())
	{
		FMobaCombatRequest_Locomotion Request;
		Request.Destination = Location;
		Request.AcceptanceRadius = AcceptanceRadius;
		Request.WaypointRadius = WaypointRadius;
		Port->StartMove(Request);
	}
}

void UMobaCombatComponent::Client_StopPredictedMove_Implementation()
{
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		!Pawn || !Pawn->IsLocallyControlled())
	{
		return;
	}
	
	if (IMobaCombatPort_Locomotion* Port = StateMachine.GetLocomotionPort())
	{
		Port->StopMove();
	}
}

void UMobaCombatComponent::SubmitMoveToOnAuthority(const FVector& Location)
{
	SubmitCommandWithAuthority(FMobaCombatCommand::MoveTo(Location));
}

void UMobaCombatComponent::SubmitStopOnAuthority()
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Stop());
}

void UMobaCombatComponent::SubmitAttackOnAuthority(AActor* Target)
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Attack(Target));
}

void UMobaCombatComponent::CacheLocation()
{
	if (const FMobaCombatIntent& Intent = IntentStore.GetIntent(); Intent.Target.IsValid())
	{
		CachedTargetLocation = Intent.Target->GetActorLocation();
	}
}

void UMobaCombatComponent::HandleStateMachineEventCallback(const FMobaCombatEvent_Locomotion& Event)
{
	EvaluatePlannedTransition(&Event);
}

void UMobaCombatComponent::TryActiveNormalAttack(const FMobaCombatRequest_Action& Request)
{
	const EMobaCombatStartResult_Action Result = ActionMap[NormalAttackType]->StartAction(Request);
	if (Result != EMobaCombatStartResult_Action::Accepted)
	{
		return;
	}
}

void UMobaCombatComponent::BindNormalAttackEvent()
{
	if (bHasBindNormalAttackEvent)
	{
		return;
	}
	
	if (!CombatTagIsValid(NormalAttackType) || !ActionMap.Contains(NormalAttackType))
	{
		return;
	}
	
	bHasBindNormalAttackEvent = true;
	ActionMap[NormalAttackType]->SetEventCallback([this] (const FMobaCombatEvent_Action& Event)
	{
		HandleAction_EventNormalAttack(Event);
	});
}

void UMobaCombatComponent::HandleAction_EventNormalAttack(const FMobaCombatEvent_Action& Event)
{
	if (Event.ActionState == EMobaCombatActionState::End)
	{
		EvaluatePlannedTransition(nullptr);
	}
}

