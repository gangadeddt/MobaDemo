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

bool UMobaCombatAbility_Death::EnterAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!IsValid(DeathMontage))
	{
		UE_LOG(LogMobaCombatGAS, Error, TEXT("[UMobaCombatAbility_NormalAttack_Melee::EnterAbility] 未配置死亡蒙太奇"));
		return false;
	}
	
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	Startup();
	return true;
}

void UMobaCombatAbility_Death::Startup()
{
	Super::Startup();
	
	UAbilityTask_PlayMontageAndWait* DeathTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Moba Normal Attack Melee",
		DeathMontage,
		1.f);
	DeathTask->OnCompleted.AddDynamic(this, &ThisClass::HandleDeathMontageCompleted);
	DeathTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->ReadyForActivation();
}

void UMobaCombatAbility_Death::HandleDeathMontageCompleted()
{
	if (AActor* Avatar = GetAvatarActorFromActorInfo())
	{
		Avatar->SetActorHiddenInGame(true);
	}
	
	K2_EndAbility();
}
