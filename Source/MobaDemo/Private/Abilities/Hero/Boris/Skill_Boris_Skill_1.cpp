#include "Abilities/Hero/Boris/Skill_Boris_Skill_1.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "ActionTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/MobaTags.h"

FGameplayTag USkill_Boris_Skill_1::GetActionType() const
{
	return CombatTags::Skill::Skill_1;
}

EMobaCombatStartActionResult USkill_Boris_Skill_1::StartAction(const FMobaCombatActionContext& Request)
{
	if (!Request.Instigator.IsValid())
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	if (!IsValid(SkillMontage))
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[UMobaCombatAbility_NormalAttack_Melee::EnterAbility] 未配置攻击蒙太奇"));
		return EMobaCombatStartActionResult::Rejected;
	}
	
	AActor* Instigator = Request.Instigator.Get();
	if (GetAvatarActorFromActorInfo() != Instigator)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Instigator);
	if (!IsValid(ASC))
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(GetClass());
	if (!Spec)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	if (!CanActivateAbility(Spec->Handle, ASC->AbilityActorInfo.Get()))
	{
		return EMobaCombatStartActionResult::Blocked;
	}
	
	if (!ASC->TryActivateAbility(Spec->Handle))
	{
		return EMobaCombatStartActionResult::Blocked;
	}
	
	return EMobaCombatStartActionResult::Accepted;
}

bool USkill_Boris_Skill_1::EnterAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	TriggerCallback(MakeEvent());
	
	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, 
		CombatTags::Events::AttackConform, 
		nullptr, 
		true);
	ListenTask->EventReceived.AddDynamic(this, &ThisClass::HandleAttackConform);
	ListenTask->ReadyForActivation();
	
	Startup();
	return true;
}

void USkill_Boris_Skill_1::Startup()
{
	Super::Startup();
	TriggerCallback(MakeEvent());
	
	UAbilityTask_PlayMontageAndWait* Task = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Moba Normal Attack Melee",
		SkillMontage,
		1.f);
	Task->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	Task->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	Task->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	Task->ReadyForActivation();
}

void USkill_Boris_Skill_1::HandleAttackConform(FGameplayEventData Event)
{
	TriggerAbility();
	UE_LOG(LogTemp, Warning, TEXT("[USkill_Boris_Skill_1::HandleAttackConform] 技能命中"));
}
