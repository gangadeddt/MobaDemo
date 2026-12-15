#include "Abilities/Base/GA_BaseDeath.h"

#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"

UGA_BaseDeath::UGA_BaseDeath()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Death).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
}

void UGA_BaseDeath::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	check(IsValid(DeathMontage));
	if (!IsValid(DeathMontage))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseDeath::ActivateAbility] 死亡蒙太奇未配置"));
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* DeathTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "DeathMontage", DeathMontage);
	DeathTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	DeathTask->ReadyForActivation();
}
