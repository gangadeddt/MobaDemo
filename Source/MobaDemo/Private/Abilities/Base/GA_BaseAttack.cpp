#include "Abilities/Base/GA_BaseAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Base/MobaHeroBase.h"
#include "Base/MobaOrderComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"
#include "Tags/EventTags.h"
#include "Tags/SetByCallerTags.h"
#include "Tags/StateTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UGA_BaseAttack::UGA_BaseAttack()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Attack).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = false;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
	
	ActivationBlockedTags.AddTag(State::Gameplay::Death);
	CancelAbilitiesWithTag.AddTag(AbilityTags::Base::Move);
	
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

	UE_LOG(LogTemp, Warning, TEXT("[UGA_BaseAttack::ActivateAbility] Attack"));
	if (!TriggerEventData || !IsValid(TriggerEventData->OptionalObject))
	{
		K2_EndAbility();
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("[UGA_BaseAttack::ActivateAbility] 111"));
	if (
		const IMobaBaseInterface* BaseInterface = Cast<IMobaBaseInterface>(GetAvatarActorFromActorInfo());
		BaseInterface && !BaseInterface->IsAlive()
		)
	{
		K2_EndAbility();
		return;
	}
	
	const AActor* TargetActor = Cast<AActor>(TriggerEventData->OptionalObject);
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
	
	if (!HandleMontage())
	{
		K2_EndAbility();
		return;
	}
	
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->SetLooseGameplayTagCount(State::Gameplay::AttackWindup, 1); // 添加攻击前摇标签
	}
	
	if (const ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo()))
	{
		Character->GetCharacterMovement()->StopMovementImmediately(); // 立即停止移动
	}
	
	Target = const_cast<AActor*>(TargetActor);

	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Events::Gameplay::AttackConfirm, nullptr, true);
	ListenTask->EventReceived.AddDynamic(this, &ThisClass::OnAttackConfirm);
	ListenTask->ReadyForActivation();

	// 面向目标
	UMobaBlueprintFunctionLibrary::RotateActorFaceToTarget(GetAvatarActorFromActorInfo(), TargetActor->GetActorLocation());
	
	// 发起攻击
	UAbilityTask_PlayMontageAndWait* AttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, "AttackMontage", AttackMontage, AnimRate);
	AttackTask->OnCompleted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnInterrupted.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->OnCancelled.AddDynamic(this, &ThisClass::K2_EndAbility);
	AttackTask->ReadyForActivation();
}

void UGA_BaseAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	// 清空非必要标签
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo_Ensured())
	{
		ASC->SetLooseGameplayTagCount(State::Gameplay::AttackBackswing, 0);
		ASC->SetLooseGameplayTagCount(State::Gameplay::AttackWindup, 0);
	}
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_BaseAttack::OnAttackConfirm(FGameplayEventData Payload)
{
	UAbilitySystemComponent* InstigatorASC = GetAbilitySystemComponentFromActorInfo_Ensured();
	if (InstigatorASC)
	{
		InstigatorASC->SetLooseGameplayTagCount(State::Gameplay::AttackWindup, 0); // 前摇结束
		InstigatorASC->SetLooseGameplayTagCount(State::Gameplay::AttackBackswing, 1); // 攻击后摇
	}
	else
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[UGA_BaseAttack::OnAttackConfirm] ASC 已失效"));
		return;
	}
	
	if (const AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (UMobaOrderComponent* OrderComponent = Character->GetOrderComponent())
		{
			OrderComponent->NotifyOnAttackConfirmed();
		}
	}
	
	if (!InstigatorASC->IsOwnerActorAuthoritative())
	{
		return;
	}
	
	if (!Target.IsValid() || !IsValid(GetAvatarActorFromActorInfo()))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack::OnAttackConfirm] 目标已失效"));
		return;
	}
	
	const AMobaBaseCharacter* Self = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (
		const IMobaBaseInterface* TargetInterface = Cast<IMobaBaseInterface>(Target.Get());
		!TargetInterface || !TargetInterface->IsAlive() || !Self ||  !Self->IsAlive()
	) // 自身已死亡或者目标已死亡不需要触发效果
	{
		K2_EndAbility();
		return;
	}
	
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
		return;
	}
	
	SpecHandle.Data->SetSetByCallerMagnitude(SetByCallerTags::ApplyDamage, -Damage.GetValue());
	if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target.Get()))
	{
		TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

bool UGA_BaseAttack::HandleMontage()
{
	if (!IsValid(AttackMontage))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack] 攻击蒙太奇动画未配置"));
		return false;
	}
	const float OriginTime = AttackMontage->GetPlayLength();
	if (OriginTime <= 0.f)
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UGA_BaseAttack] 攻击蒙太奇时长无效"));
		return false;
	}

	// 整段蒙太奇时长 = 攻击间隔; 前摇/后摇按比例缩放
	const AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	const float Interval = UMobaBlueprintFunctionLibrary::GetAttackInterval(Character);
	AnimRate = FMath::Clamp(OriginTime / Interval, 0.1f, 10.f);
	return true;
}
