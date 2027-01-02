#include "Components/MobaCombatComponent.h"

#include "MobaCombatCommand.h"
#include "MobaCombatCore.h"
#include "MobaCombatTags.h"
#include "Adapters/MobaCombatCharacterLocomotionPort.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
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
	
	if (bPendingActionEvaluation)
	{
		bPendingActionEvaluation = false;
		EvaluatePlannedTransition(nullptr);
	}
	
	if (StateMachine.GetCurrentStateTag() == CombatTags::State::Action)
	{
		AccumulativeTime = 0.f;
		return;
	}
	
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	if (Intent.Type != CombatTags::Intent::AttackTarget)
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
	
	if (Intent.Type == CombatTags::Intent::AttackTarget)
	{
		AccumulativeTime += DeltaTime;
		
		if (AccumulativeTime >= DefaultRefreshAttackTargetPeriod)
		{
			AccumulativeTime = 0.f;
			EvaluatePlannedTransition(nullptr);
		}
	}
}

void UMobaCombatComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(ThisClass, ActionMap, COND_OwnerOnly);
}

FMobaCombatSubmitResult UMobaCombatComponent::SubmitCommandWithAuthority(const FMobaCombatCommand& Command)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::NotAuthority);
	}
	
	if (StateMachine.GetCurrentStateTag() == CombatTags::State::Dead &&
		Command.Type != CombatTags::Command::Revive)
	{
		return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidCommandInCurrentState);
	}
	
	if (Command.Type == CombatTags::Command::Move)
	{
		if (Command.Location.ContainsNaN())
		{
			return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidCommand);
		}
		
		IntentStore.SetIntent(FMobaCombatIntent::MoveToLocation(Command.Location));
		EvaluatePlannedTransition(nullptr);
		
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == CombatTags::Command::Stop)
	{
		IntentStore.ClearIntent();
		EvaluatePlannedTransition(nullptr);
		
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == CombatTags::Command::Attack)
	{
		if (!Command.Target.IsValid())
		{
			return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidTarget);
		}
		if (!HasAction(Command.ActionType))
		{
			return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidAction);
		}
		
		AccumulativeTime = 0.f;
		IntentStore.SetIntent(FMobaCombatIntent::AttackTarget(Command.Target.Get(), Command.ActionType));
		EvaluatePlannedTransition(nullptr);
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == CombatTags::Command::Dead)
	{
		IntentStore.SetIntent(FMobaCombatIntent::ToDeath());
		EvaluatePlannedTransition(nullptr);
		FMobaCombatActionContext DeathRequest;
		DeathRequest.ActionType = DeathActionType;
		DeathRequest.Instigator = GetOwner();
		DeathRequest.Target = GetOwner();
		TryActiveAction(DeathRequest);
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == CombatTags::Command::Revive)
	{
		IntentStore.SetIntent(FMobaCombatIntent::Revive());
		EvaluatePlannedTransition(nullptr);
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	if (Command.Type == CombatTags::Command::Cast)
	{
		if (!CombatTagIsValid(Command.ActionType))
		{
			return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidAction);
		}
		
		if (ActiveActionPort.IsValid() && ActiveActionType == Command.ActionType)
		{
			return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidCommandInCurrentState);
		}
		
		IntentStore.SetIntent(FMobaCombatIntent::Casting(
			Command.ActionType, 
			Command.Target.Get(),
			Command.Location,
			Command.Direction));
		EvaluatePlannedTransition(nullptr);
		return FMobaCombatSubmitResult::MakeAccepted();
	}
	
	return FMobaCombatSubmitResult::MakeRejected(CombatTags::Reason::InvalidCommand);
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
	if (!InPort || InPort == StateMachine.GetLocomotionPort())
	{
		return;
	}
	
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
	if (!Action || !CombatTagIsValid(Action->GetActionType()))
	{
		return;
	}
	
	ActionMap.Emplace(Action);
	
	Action->SetEventCallback([this](const FMobaCombatEvent_Action& Event)
	{
		HandleEvent_Action(Event);
	});
}

void UMobaCombatComponent::SetNormalAttackActionType(const FGameplayTag& Type)
{
	if (!CombatTagIsValid(Type))
	{
		return;
	}
	
	NormalAttackActionType = Type;
}

void UMobaCombatComponent::SetDeathActionType(const FGameplayTag& Type)
{
	if (!CombatTagIsValid(Type))
	{
		return;
	}
	
	DeathActionType = Type;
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

void UMobaCombatComponent::RequestAttackTarget(AActor* Target, const FGameplayTag& ActionType)
{
	if (!GetOwner() || !IsValid(Target))
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitAttackOnAuthority(Target, ActionType);
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner());
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestAttack(Target, ActionType);
	}
}

void UMobaCombatComponent::RequestDeath()
{
	if (!GetOwner())
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitDeathOnAuthority();
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner()); 
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestDeath();
	}
}

void UMobaCombatComponent::RequestRevival()
{
	if (!GetOwner())
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitRevivalOnAuthority();
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner()); 
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestRevival();
	}
}

void UMobaCombatComponent::RequestCast(const FGameplayTag& ActionType, AActor* Target, const FVector& Location, const FVector& Direction)
{
	if (!GetOwner())
	{
		return;
	}
	
	if (GetOwner()->HasAuthority())
	{
		SubmitCastOnAuthority(ActionType, Target, Location, Direction);
		return;
	}
	
	if (const APawn* Pawn = Cast<APawn>(GetOwner()); 
		Pawn && Pawn->IsLocallyControlled())
	{
		Server_RequestCast(ActionType, Target, Location, Direction);
	}
}

void UMobaCombatComponent::EvaluatePlannedTransition(FMobaCombatEvent_Locomotion* Event)
{
	FMobaCombatPlanPreInfo PreInfo;
	PreInfo.CurrentStateTag = StateMachine.GetCurrentStateTag();
	PreInfo.IntentStore = &IntentStore;
	PreInfo.LocomotionEvent = Event;
	PreInfo.TargetingPort = TargetingPort;
	
	const auto& [DesiredState, MoveDestination, bHasMoveDestination] = 
		Planner.DecideNextState(PreInfo);
	
	if (!CombatTagIsValid(DesiredState))
	{
		return;
	}
	
	FMobaCombatStateTransitionRequest TransitionRequest;
	TransitionRequest.StateTag = DesiredState;
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (DesiredState == CombatTags::State::Locomotion && bHasMoveDestination)
	{
		TransitionRequest.LocomotionRequest.Destination = MoveDestination;
		TransitionRequest.LocomotionRequest.AcceptanceRadius = DefaultMoveAcceptanceRadius;
	}
	
	if (DesiredState == CombatTags::State::Action && 
		Intent.Type == CombatTags::Intent::AttackTarget)
	{
		if (HasAction(Intent.ActionType))
		{
			FMobaCombatActionContext NormalAttackRequest;
			NormalAttackRequest.ActionType = Intent.ActionType;
			NormalAttackRequest.Instigator = GetOwner();
			NormalAttackRequest.Target = Intent.Target;
			
			if (TryActiveAction(NormalAttackRequest) != EMobaCombatStartActionResult::Accepted)
			{
				TransitionRequest.StateTag = CombatTags::State::Idle;
			}
			else
			{
				TransitionRequest.ActionRequest = NormalAttackRequest;
			}
		}
		else
		{
			IntentStore.ClearIntent();
			TransitionRequest.StateTag = CombatTags::State::Idle;
		}
	}
	
	if (DesiredState == CombatTags::State::Action &&
		Intent.Type == CombatTags::Intent::Casting)
	{
		if (HasAction(Intent.ActionType))
		{
			FMobaCombatActionContext ActionRequest;
			ActionRequest.ActionType = Intent.ActionType;
			ActionRequest.Instigator = GetOwner();
			ActionRequest.Target = Intent.Target;
			ActionRequest.Location = Intent.Location;
			ActionRequest.Direction = Intent.Direction;
			
			if (TryActiveAction(ActionRequest) != EMobaCombatStartActionResult::Accepted)
			{
				TransitionRequest.StateTag = CombatTags::State::Idle;
			}
			else
			{
				TransitionRequest.ActionRequest = ActionRequest;
			}
		}
		else
		{
			IntentStore.ClearIntent();
			TransitionRequest.StateTag = CombatTags::State::Idle;
		}
	}
	
	if (StateMachine.GetCurrentStateTag() == CombatTags::State::Action &&
		TransitionRequest.StateTag != CombatTags::State::Action)
	{
		TryCancelActiveAction();
	}
	
	CacheLocation();
	const bool bWasLocomotion = StateMachine.IsInLocomotion();
	if (!StateMachine.RequestTransition(TransitionRequest))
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

void UMobaCombatComponent::Server_RequestAttack_Implementation(AActor* Target, const FGameplayTag& ActionType)
{
	if (!IsValid(Target))
	{
#ifdef WITH_EDITOR
		UE_LOG(LogMobaCombatCore, Warning, TEXT("[UMobaCombatComponent::Server_RequestAttack] 目标无效"));
#endif
		return;
	}
	
	SubmitAttackOnAuthority(Target, ActionType);
}

void UMobaCombatComponent::Server_RequestStop_Implementation()
{
	SubmitStopOnAuthority();
}

void UMobaCombatComponent::Server_RequestMoveTo_Implementation(const FVector& Location)
{
	SubmitMoveToOnAuthority(Location);
}

void UMobaCombatComponent::Server_RequestDeath_Implementation()
{
	SubmitDeathOnAuthority();
}

void UMobaCombatComponent::Server_RequestRevival_Implementation()
{
	SubmitRevivalOnAuthority();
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

void UMobaCombatComponent::Server_RequestCast_Implementation(const FGameplayTag& ActionType, AActor* Target,
	const FVector& Location, const FVector& Direction)
{
	SubmitCastOnAuthority(ActionType, Target, Location, Direction);
}

void UMobaCombatComponent::Client_TryActiveAction_Implementation(const FMobaCombatActionContext& Request)
{
	const auto& Action = FindActionByType(Request.ActionType);
	if (!Action)
	{
		UE_LOG(LogMobaCombatCore, Error, 
			TEXT("[UMobaCombatComponent::Client_TryActiveAction] Action %s is not exist in client"),
			*Request.ActionType.ToString());
		return;
	}
	
	if (Action->GetActionType() != Request.ActionType)
	{
		UE_LOG(LogMobaCombatCore, Error, 
			TEXT("[UMobaCombatComponent::Client_TryActiveAction] ActionType: %s != Request.ActionType: %s"),
			*Request.ActionType.ToString(), *Request.ActionType.ToString());
		return;
	}
	
	if (Action->StartAction(Request) != EMobaCombatStartActionResult::Accepted)
	{
		UE_LOG(LogMobaCombatCore, Error, TEXT("[UMobaCombatComponent::Client_TryActiveAction] Action %s start failed"),
			*Request.ActionType.ToString());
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

void UMobaCombatComponent::SubmitAttackOnAuthority(AActor* Target, const FGameplayTag& ActionType)
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Attack(Target, ActionType));
}

void UMobaCombatComponent::SubmitDeathOnAuthority()
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Death());
}

void UMobaCombatComponent::SubmitRevivalOnAuthority()
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Revive());
}

void UMobaCombatComponent::SubmitCastOnAuthority(const FGameplayTag& ActionType, AActor* Target, const FVector& Location, 
	const FVector& Direction)
{
	SubmitCommandWithAuthority(FMobaCombatCommand::Cast(ActionType, Target, Location, Direction));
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
	// TODO 切换成更优的方案
	FMobaCombatEvent_Locomotion Temp = Event;
	EvaluatePlannedTransition(&Temp);
}

EMobaCombatStartActionResult UMobaCombatComponent::TryActiveAction(FMobaCombatActionContext& Request)
{
	const auto& Action = FindActionByType(Request.ActionType);
	if (!Action)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	ActiveActionPort = Action;
	ActiveActionType = Request.ActionType;
	bPendingActionEvaluation = false;
	
	const FMobaCombatActionInfo Info = Action->GetActionInfo();
	Request.bNeedTriggerLocally = Info.bNeedTriggerLocally;
	
	const EMobaCombatStartActionResult Result = Action->StartAction(Request);
	
	return Result;
}

void UMobaCombatComponent::TryCancelActiveAction()
{
	ActiveActionType = CombatTags::None;
	
	if (ActiveActionPort.IsValid())
	{
		ActiveActionPort->CancelAction();
		ActiveActionPort = nullptr;
		// TODO 客户端能力取消
	}
}

void UMobaCombatComponent::FaceActionTarget(const AActor* Target)
{
	if (!IsValid(GetOwner()) || !IsValid(Target))
	{
		return;
	}
	
	FVector Dir = Target->GetActorLocation() - GetOwner()->GetActorLocation();
	Dir.Z = 0.f;
	Dir.Normalize();
	
	Client_ApplyActionFacing(Dir.Rotation());
}

void UMobaCombatComponent::Client_ApplyActionFacing_Implementation(FRotator Facing)
{
	if (!IsValid(GetOwner()))
	{
		return;
	}
	
	GetOwner()->SetActorRotation(Facing);
}

TScriptInterface<IMobaCombatPort_Action> UMobaCombatComponent::FindActionByType(const FGameplayTag& ActionType)
{
	for (auto& Action : ActionMap)
	{
		if (Action->GetActionType() == ActionType)
		{
			return Action;
		}
	}
		
	return nullptr;
}

bool UMobaCombatComponent::HasAction(const FGameplayTag& ActionType)
{
	return FindActionByType(ActionType) != nullptr;
}

void UMobaCombatComponent::HandleEvent_Action(const FMobaCombatEvent_Action& Event)
{
	if (Event.ActionType != ActiveActionType)
	{
		return;
	}
	
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (Event.ActionState == EMobaCombatActionPhase::End)
	{
		ActiveActionPort = nullptr;
		ActiveActionType = CombatTags::None;
		
		if (Intent.Type == CombatTags::Intent::Casting &&
			Intent.ActionType == Event.ActionType) // 施法结束清楚意图下一次状态决断正常进行
		{
			IntentStore.ClearIntent();
		}
		
		bPendingActionEvaluation = true;
	}
}

