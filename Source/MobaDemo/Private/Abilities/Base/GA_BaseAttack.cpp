#include "Abilities/Base/GA_BaseAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Base/MobaHeroBase.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"
#include "Tags/EventTags.h"
#include "Tags/SetByCallerTags.h"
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

	if (
		const IMobaBaseInterface* BaseInterface = Cast<IMobaBaseInterface>(GetAvatarActorFromActorInfo());
		BaseInterface && !BaseInterface->IsAlive()
		)
	{
		K2_EndAbility();
		return;
	}
	
	const AActor* TargetActor = Cast<AActor>(TriggerEventData->OptionalObject);
	//UE_LOGFMT(LogMobaAbilities, Warning, "[UGA_BaseAttack::ActivateAbility] Target => {0}", TargetActor->GetName());
	if (!IsValid(TargetActor))
	{
		K2_EndAbility();
		return;
	}
	if (const IMobaBaseInterface* Interface = Cast<IMobaBaseInterface>(TargetActor); !Interface || !Interface->IsAlive())
	{
		K2_EndAbility();
		return;
	}
	
	Target = const_cast<AActor*>(TargetActor);

	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Events::Gameplay::AttackConfirm);
	ListenTask->EventReceived.AddDynamic(this, &ThisClass::OnAttackConfirm);
	ListenTask->ReadyForActivation();

	// 面向目标
	UMobaBlueprintFunctionLibrary::RotateActorFaceToTarget(GetAvatarActorFromActorInfo(), TargetActor->GetActorLocation());
	
	checkf(IsValid(AttackMontage), TEXT("[UGA_BaseAttack] 攻击蒙太奇动画未配置"));
	if (!IsValid(AttackMontage))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack] 攻击蒙太奇动画未配置"));
		return;
	}
	
	// 发起攻击
	UAbilityTask_PlayMontageAndWait* AttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "AttackMontage", AttackMontage);
	AttackTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->ReadyForActivation();
}

void UGA_BaseAttack::OnAttackConfirm(FGameplayEventData Payload)
{
	if (!Target.IsValid() || !IsValid(GetAvatarActorFromActorInfo()))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack::OnAttackConfirm] 目标已失效"));
		return;
	}
	
	const UAbilitySystemComponent* InstigatorASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	const FGameplayEffectContextHandle EffectContextHandle = InstigatorASC->MakeEffectContext();
	const FGameplayEffectSpecHandle SpecHandle = InstigatorASC->MakeOutgoingSpec(ApplyDamageEffect, GetAbilityLevel(), EffectContextHandle);
	
	if (!SpecHandle.IsValid())
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack::OnAttackConfirm] SpecHandle 无效"));
		return;
	}
	
	TOptional<float> Damage = UMobaBlueprintFunctionLibrary::CalculateBaseAttackDamage(GetAvatarActorFromActorInfo(), Target.Get());
	if (!Damage.IsSet())
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack::OnAttackConfirm] 伤害计算无效"));
	}
	
	SpecHandle.Data->SetSetByCallerMagnitude(SetByCallerTags::ApplyDamage, -Damage.GetValue());
	if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target.Get()))
	{
		TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}
