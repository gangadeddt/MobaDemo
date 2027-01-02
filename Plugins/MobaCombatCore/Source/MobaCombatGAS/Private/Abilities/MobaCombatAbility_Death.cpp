#include "Abilities/MobaCombatAbility_Death.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "ActionTags.h"
#include "MobaCombatGAS.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UMobaCombatAbility_Death::UMobaCombatAbility_Death()
{
	ActionType = CombatTags::Action::ToDeath;
	bNeedTriggerLocally = true;
}

EMobaCombatStartActionResult UMobaCombatAbility_Death::StartAction(const FMobaCombatActionContext& Request)
{
	if (!IsValid(DeathMontage))
	{
		UE_LOG(LogMobaCombatGAS, Error, TEXT("[UMobaCombatAbility_NormalAttack_Melee::EnterAbility] 未配置死亡蒙太奇"));
		return EMobaCombatStartActionResult::Rejected;
	}
	
	return EMobaCombatStartActionResult::Accepted;
}

bool UMobaCombatAbility_Death::EnterAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	TriggerCallback(MakeEvent());
	
	Startup();
	return true;
}

void UMobaCombatAbility_Death::Startup()
{
	Super::Startup();
	TriggerCallback(MakeEvent());
	
	UAbilityTask_PlayMontageAndWait* DeathTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Moba Normal Attack Melee",
		DeathMontage,
		1.f);
	DeathTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->ReadyForActivation();
}

void UMobaCombatAbility_Death::ExitAbility(bool bCanceled)
{
	Super::ExitAbility(bCanceled);
	TriggerCallback(MakeEvent());
}
