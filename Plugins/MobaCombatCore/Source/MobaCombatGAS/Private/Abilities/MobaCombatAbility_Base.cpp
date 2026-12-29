#include "Abilities/MobaCombatAbility_Base.h"

#include "MobaCombatTags.h"

UMobaCombatAbility_Base::UMobaCombatAbility_Base()
{
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
}

FGameplayTag UMobaCombatAbility_Base::GetActionType() const
{
	return CombatTags::None;
}

EMobaCombatStartActionResult UMobaCombatAbility_Base::StartAction(const FMobaCombatActionContext& Request)
{
	return EMobaCombatStartActionResult::Rejected;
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

void UMobaCombatAbility_Base::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                              const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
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
	CurrentState = EMobaCombatActionPhase::Begin;
	
	return true;
}

void UMobaCombatAbility_Base::Startup()
{
	CurrentState = EMobaCombatActionPhase::Startup;
}

void UMobaCombatAbility_Base::TriggerAbility()
{
	CurrentState = EMobaCombatActionPhase::Triggered;
}

void UMobaCombatAbility_Base::Recovery()
{
	CurrentState = EMobaCombatActionPhase::Recovery;
}

void UMobaCombatAbility_Base::ExitAbility(bool bCanceled)
{
	CurrentState = EMobaCombatActionPhase::End;
}

FMobaCombatEvent_Action UMobaCombatAbility_Base::MakeEvent() const
{
	FMobaCombatEvent_Action Event;
	Event.ActionType = GetActionType();
	Event.ActionState = GetCurrentState();
	
	return Event;
}

void UMobaCombatAbility_Base::TriggerCallback(const FMobaCombatEvent_Action& Event) const
{
	for (const auto& Callback : Callbacks)
	{
		Callback(Event);
	}
}


