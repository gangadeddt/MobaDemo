#include "Abilities/MobaCombatAbility_Base.h"

#include "AbilitySystemComponent.h"
#include "MobaCombatGAS.h"
#include "MobaCombatTags.h"
#include "Net/UnrealNetwork.h"

UMobaCombatAbility_Base::UMobaCombatAbility_Base()
{
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
	
	ActionType = CombatTags::None;
}

void UMobaCombatAbility_Base::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION(ThisClass, ActionContext, COND_OwnerOnly);
}

FMobaCombatActionInfo UMobaCombatAbility_Base::GetActionInfo() const
{
	FMobaCombatActionInfo Info;
	Info.ActionType = ActionType;
	Info.OwnerActor = GetAvatarActorFromActorInfo();
	Info.bNeedTriggerLocally = bNeedTriggerLocally;
	
	return Info;
}

EMobaCombatStartActionResult UMobaCombatAbility_Base::StartAction(const FMobaCombatActionContext& Request)
{
	if (!GetOwningActorFromActorInfo() || !GetOwningActorFromActorInfo()->HasAuthority())
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	PackActionContext(Request);
	return EMobaCombatStartActionResult::Accepted;
}

void UMobaCombatAbility_Base::CancelAction()
{
	if (IsActive())
	{
		K2_CancelAbility();
	}
}

void UMobaCombatAbility_Base::SetEventCallback(const FMobaCombatEventCallback_Action& Callback)
{
	Callbacks.Emplace(Callback);
}

void UMobaCombatAbility_Base::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData))
	{
		K2_EndAbility();
	}
}

void UMobaCombatAbility_Base::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	ExitAbility(bWasCancelled);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UMobaCombatAbility_Base::EnterAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	TriggerCallbackByPhase(EMobaCombatActionPhase::Begin);
	return true;
}

void UMobaCombatAbility_Base::Startup()
{
	TriggerCallbackByPhase(EMobaCombatActionPhase::Startup);
}

void UMobaCombatAbility_Base::TriggerAbility()
{
	TriggerCallbackByPhase(EMobaCombatActionPhase::Triggered);
}

void UMobaCombatAbility_Base::Recovery()
{
	TriggerCallbackByPhase(EMobaCombatActionPhase::Recovery);
}

void UMobaCombatAbility_Base::ExitAbility(bool bCanceled)
{
	TriggerCallbackByPhase(EMobaCombatActionPhase::End);
}

void UMobaCombatAbility_Base::TriggerCallbackByPhase(const EMobaCombatActionPhase& Phase)
{
	CurrentState = Phase;
	
	FMobaCombatEvent_Action Event;
	Event.ActionType = GetActionType();
	Event.ActionState = GetCurrentState();
	
	TriggerCallback(Event);
}

void UMobaCombatAbility_Base::TriggerCallback(const FMobaCombatEvent_Action& Event) const
{
	for (const auto& Callback : Callbacks)
	{
		Callback(Event);
	}
}

EMobaCombatStartActionResult UMobaCombatAbility_Base::TryActivateSelf(bool bAllowRemoteActivation) const
{
	if (IsActive())
	{
		return EMobaCombatStartActionResult::Blocked;
	}
	
	UE_LOG(LogTemp, Warning, 
		TEXT("IsServer: %d, ActorInfo: %d"), 
		GetTypedOuter<AActor>()->HasAuthority(),
		CurrentActorInfo != nullptr);
	
	if (!CurrentActorInfo)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (!IsValid(ASC))
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	const FGameplayAbilitySpecHandle SpecHandle = GetCurrentAbilitySpecHandle();
	UE_LOG(LogTemp, Warning, TEXT("Spec Is Valid: %d"), SpecHandle.IsValid());
	if (!CanActivateAbility(SpecHandle, ASC->AbilityActorInfo.Get()))
	{
		return EMobaCombatStartActionResult::Blocked;
	}
	
	if (!ASC->TryActivateAbility(SpecHandle, bAllowRemoteActivation))
	{
		return EMobaCombatStartActionResult::Blocked;
	}

	return EMobaCombatStartActionResult::Accepted;
}

void UMobaCombatAbility_Base::PackActionContext(const FMobaCombatActionContext& Context)
{
	if (!GetAvatarActorFromActorInfo() || !GetAvatarActorFromActorInfo()->HasAuthority())
	{
		return;
	}
	
	ActionContext = Context;
	ActionContext.Sequence = Sequence++;
}

bool UMobaCombatAbility_Base::ContextIsValid() const
{
	return ActionContext.ActionType == GetActionType() && ActionContext.Sequence >= Sequence;
}

void UMobaCombatAbility_Base::OnRep_ActionContext()
{
	if (!GetCurrentActorInfo())
	{
		UE_LOG(LogTemp, Warning, TEXT("No CurrentActorInfo Owner: %s"), *GetTypedOuter<AActor>()->GetName());
		return;
	}
	
	// UE_LOG(LogTemp, Warning, TEXT("Owner: %s"), *GetTypedOuter<AActor>()->GetName());
	// UE_LOG(LogTemp, Warning, TEXT("IsLocallyControlled: %d"), IsLocallyControlled());
	
	if (!ContextIsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Context is not valid"));
		return;
	}

	if (IsActive())
	{
		UE_LOG(LogTemp, Warning, TEXT("bWaitingForContext: %d, Active: %d"), bWaitingForContext, IsActive());
		return;
	}
	
	bWaitingForContext = false;
	if (TryActivateSelf() != EMobaCombatStartActionResult::Accepted)
	{
		UE_LOG(LogMobaCombatGAS, Error, 
			TEXT("[UMobaCombatAbility_Base:OnRep_ActionContext] trigger action %s locally failed"),
			*ActionType.ToString());
	}
}
