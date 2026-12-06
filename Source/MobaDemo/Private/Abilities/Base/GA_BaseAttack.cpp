#include "Abilities/Base/GA_BaseAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Base/MobaHeroBase.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerController.h"
#include "Tags/AbilityTags.h"
#include "Tags/EventTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UGA_BaseAttack::UGA_BaseAttack()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Attack).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
	
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = AbilityTags::Base::Attack;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);
}

void UGA_BaseAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                     const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                     const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!TriggerEventData || !IsValid(TriggerEventData->OptionalObject))
	{
		K2_EndAbility();
		return;
	}
	
	AMobaHeroBase* Hero = Cast<AMobaHeroBase>(GetAvatarActorFromActorInfo());
	if (!IsValid(Hero)) return;
	
	const AActor* TargetActor = Cast<AActor>(TriggerEventData->OptionalObject);
	if (!IsValid(TargetActor)) return;
	
	if (!IsValid(ListenTask)) // 只需要实例化一次
	{
		ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Events::Gameplay::AttackConfirm);
		ListenTask->EventReceived.AddDynamic(this, &ThisClass::OnAttackConfirm);
		ListenTask->ReadyForActivation();
	}
	
	// 面向目标
	UMobaBlueprintFunctionLibrary::RotateActorFaceToTarget(Hero, TargetActor->GetActorLocation());
	
	checkf(IsValid(AttackMontage), TEXT("[UGA_BaseAttack] 攻击蒙太奇动画未配置"));
	if (!IsValid(AttackMontage))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack] 攻击蒙太奇动画未配置"));
		return;
	}
	
	// 发起攻击
	AttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "AttackMontage", AttackMontage);
	AttackTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->ReadyForActivation();
}

void UGA_BaseAttack::OnAttackConfirm(FGameplayEventData Payload)
{
	const AMobaHeroBase* Hero = Cast<AMobaHeroBase>(GetAvatarActorFromActorInfo());
	if (!IsValid(Hero)) return;
	const FVector Location = Hero->GetActorLocation() + Hero->GetActorForwardVector() * 125.f;
	
	if (bDrawDebug)
	{
		DrawDebugSphere(GetWorld(), Location, 36.f, 36, FColor::Red, false, 3.f);
	}
}
