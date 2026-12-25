#include "Abilities/MobaCombatAbility_NormalAttack_Melee.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilityTags.h"
#include "MobaCombatTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

UMobaCombatAbility_NormalAttack_Melee::UMobaCombatAbility_NormalAttack_Melee()
{
	
}

FGameplayTag UMobaCombatAbility_NormalAttack_Melee::GetActionType() const
{
	return MobaCombatTags::Action::NormalAttack;
}

EMobaCombatStartResult_Action UMobaCombatAbility_NormalAttack_Melee::StartAction(const FMobaCombatRequest_Action& Request)
{
	if (!Request.Instigator.IsValid() || !Request.Target.IsValid())
	{
		return EMobaCombatStartResult_Action::Rejected;
	}
	
	AActor* Instigator = Request.Instigator.Get();
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Instigator);
	if (!IsValid(ASC))
	{
		return EMobaCombatStartResult_Action::Rejected;
	}
	
	const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(GetClass());
	if (!Spec)
	{
		return EMobaCombatStartResult_Action::Rejected;
	}
	
	if (!CanActivateAbility(Spec->Handle, ASC->AbilityActorInfo.Get()))
	{
		return EMobaCombatStartResult_Action::Blocked;
	}
	
	Target = Request.Target;
	
	ASC->TryActivateAbility(Spec->Handle);
	return EMobaCombatStartResult_Action::Accepted;
}

bool UMobaCombatAbility_NormalAttack_Melee::EnterAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	TriggerCallback(MakeEvent());
	
	if (!IsValid(AttackMontage))
	{
		return false;
	}
	
	if (ActorInfo->IsNetAuthority() && !Target.IsValid())
	{
		return false;
	}
	
	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, 
		MobaCombatTags::Events::AttackConform, 
		nullptr, 
		true);
	ListenTask->EventReceived.AddDynamic(this, &ThisClass::HandleAttackConform);
	ListenTask->ReadyForActivation();
	
	Startup();
	
	return true;
}

void UMobaCombatAbility_NormalAttack_Melee::Startup()
{
	Super::Startup();
	TriggerCallback(MakeEvent());
	
	// TODO 增加转向
	
	UAbilityTask_PlayMontageAndWait* AttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Moba Normal Attack Melee",
		AttackMontage,
		1.f); // TODO Rate 需做匹配
	AttackTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->ReadyForActivation();
}

void UMobaCombatAbility_NormalAttack_Melee::TriggerAbility()
{
	Super::TriggerAbility();
	TriggerCallback(MakeEvent());
	
	Recovery();
}

void UMobaCombatAbility_NormalAttack_Melee::Recovery()
{
	Super::Recovery();
	TriggerCallback(MakeEvent());
}

void UMobaCombatAbility_NormalAttack_Melee::ExitAbility(bool bCanceled)
{
	Super::ExitAbility(bCanceled);
	TriggerCallback(MakeEvent());
}

FMobaCombatEvent_Action UMobaCombatAbility_NormalAttack_Melee::MakeEvent() const
{
	FMobaCombatEvent_Action Event;
	Event.ActionType = GetActionType();
	Event.ActionState = GetCurrentState();
	Event.Target = Target;
	
	return Event;
}

void UMobaCombatAbility_NormalAttack_Melee::HandleAttackConform(FGameplayEventData Payload)
{
	TriggerAbility();
	OnAttackConfirm.Broadcast(GetAvatarActorFromActorInfo(), Target.Get());
}
