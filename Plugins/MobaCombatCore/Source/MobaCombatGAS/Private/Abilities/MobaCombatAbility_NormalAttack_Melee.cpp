#include "Abilities/MobaCombatAbility_NormalAttack_Melee.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "ActionTags.h"
#include "MobaCombatGAS.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Components/MobaCombatComponent.h"

UMobaCombatAbility_NormalAttack_Melee::UMobaCombatAbility_NormalAttack_Melee()
{
	ActionType = CombatTags::Action::NormalAttack;
	bNeedTriggerLocally = true;
}

EMobaCombatStartActionResult UMobaCombatAbility_NormalAttack_Melee::StartAction(const FMobaCombatActionContext& Request)
{
	if (!Request.Instigator.IsValid() || !Request.Target.IsValid())
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	return Super::StartAction(Request);
}

bool UMobaCombatAbility_NormalAttack_Melee::EnterAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	if (!IsValid(AttackMontage))
	{
		UE_LOG(LogMobaCombatGAS, Error, TEXT("[UMobaCombatAbility_NormalAttack_Melee::EnterAbility] 未配置攻击蒙太奇"));
		return false;
	}
	
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	Target = ActionContext.Target;
	if (!Target.IsValid())
	{
		return false;
	}
	
	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, 
		CombatTags::Events::AttackConform, 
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
	
	if (GetActorInfo().IsNetAuthority())
	{
		if (const AActor* Avatar = GetAvatarActorFromActorInfo();
			IsValid(Avatar) && Target.IsValid())
		{
			if (UMobaCombatComponent* CombatComponent = Avatar->FindComponentByClass<UMobaCombatComponent>())
			{
				CombatComponent->FaceActionTarget(Target.Get());
			}
		}
	}
	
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
	
	Recovery();
}

void UMobaCombatAbility_NormalAttack_Melee::Recovery()
{
	Super::Recovery();
}

void UMobaCombatAbility_NormalAttack_Melee::ExitAbility(bool bCanceled)
{
	Super::ExitAbility(bCanceled);
}

void UMobaCombatAbility_NormalAttack_Melee::TriggerCallbackByPhase(const EMobaCombatActionPhase& Phase)
{
	CurrentState = Phase;
	
	FMobaCombatEvent_Action Event;
	Event.ActionType = GetActionType();
	Event.ActionState = GetCurrentState();
	Event.Target = Target;
	
	TriggerCallback(Event);
}

void UMobaCombatAbility_NormalAttack_Melee::HandleAttackConform(FGameplayEventData Payload)
{
	TriggerAbility();
	OnAttackConfirm.Broadcast(GetAvatarActorFromActorInfo(), Target.Get());
}
