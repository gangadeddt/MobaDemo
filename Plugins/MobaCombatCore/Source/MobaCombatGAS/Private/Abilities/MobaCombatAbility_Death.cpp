#include "Abilities/MobaCombatAbility_Death.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "ActionTags.h"
#include "MobaCombatGAS.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

FGameplayTag UMobaCombatAbility_Death::GetActionType() const
{
	return MobaCombatTags::Action::ToDeath;
}

EMobaCombatStartActionResult_Action UMobaCombatAbility_Death::StartAction(const FMobaCombatRequest_Action& Request)
{
	AActor* Target = Request.Target.Get();
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
	if (!IsValid(ASC))
	{
		return EMobaCombatStartActionResult_Action::Rejected;
	}
	
	const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(GetClass());
	if (!Spec)
	{
		return EMobaCombatStartActionResult_Action::Rejected;
	}
	
	if (!CanActivateAbility(Spec->Handle, ASC->AbilityActorInfo.Get()))
	{
		return EMobaCombatStartActionResult_Action::Blocked;
	}
	
	if (!ASC->TryActivateAbility(Spec->Handle))
	{
		return EMobaCombatStartActionResult_Action::Blocked;
	}
	
	return EMobaCombatStartActionResult_Action::Accepted;
}

bool UMobaCombatAbility_Death::EnterAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	TriggerCallback(MakeEvent());
	
	if (!IsValid(DeathMontage))
	{
		UE_LOG(LogMobaCombatGAS, Error, TEXT("[UMobaCombatAbility_NormalAttack_Melee::EnterAbility] 未配置死亡蒙太奇"));
		return false;
	}
	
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
