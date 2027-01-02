#include "Abilities/Hero/Boris/Skill_Boris_Skill_1.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "ActionTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffect.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/MobaTags.h"
#include "UObject/ConstructorHelpers.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

USkill_Boris_Skill_1::USkill_Boris_Skill_1()
{
	ActionType = CombatTags::Skill::Skill_1;
	bNeedTriggerLocally = true;
	
	static ConstructorHelpers::FClassFinder<UGameplayEffect> DamageEffectFinder(TEXT("/Game/AMoba/GE/GE_ApplyDamage"));
	if (DamageEffectFinder.Succeeded())
	{
		DamageEffect = DamageEffectFinder.Class;
	}
}

EMobaCombatStartActionResult USkill_Boris_Skill_1::StartAction(const FMobaCombatActionContext& Request)
{
	if (//bNeedTriggerLocally != Request.bNeedTriggerLocally || TODO 验证完之后再补
		ActionType != Request.ActionType)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
	
	ActionContext = Request;
	if (!Request.Instigator.IsValid())
	{
		return EMobaCombatStartActionResult::Rejected;
	}

	FVector Direction = Request.Direction;
	Direction.Z = 0.f;
	if (Direction.SizeSquared2D() < KINDA_SMALL_NUMBER || !Direction.Normalize())
	{
		return EMobaCombatStartActionResult::Rejected;
	}

	if (!IsValid(DashMontage))
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::StartAction] dash montage is not configured"));
		return EMobaCombatStartActionResult::Rejected;
	}

	if (!IsValid(ImpactMontage))
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::StartAction] impact montage is not configured"));
		return EMobaCombatStartActionResult::Rejected;
	}
	
	if (const AActor* Instigator = Request.Instigator.Get();
		GetAvatarActorFromActorInfo() != Instigator)
	{
		return EMobaCombatStartActionResult::Rejected;
	}
		
	DashDirection = Direction;
	return TryActivateSelf();
}

void USkill_Boris_Skill_1::CancelAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateCancelAbility)
{
	bCancelRequested = true;
	Super::CancelAbility(Handle, ActorInfo, ActivationInfo, bReplicateCancelAbility);
}

bool USkill_Boris_Skill_1::EnterAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (bNeedTriggerLocally && !ActorInfo->IsNetAuthority())
	{
		if (bWaitingForContext)
		{
			K2_CancelAbility();
			return false;
		}
	
		DashDirection = ActionContext.Direction;
		DashDirection.Z = 0.f;
	}
	
	Super::EnterAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	TriggerCallback(MakeEvent());

	if (!ActorInfo || DashDirection.IsNearlyZero())
	{
		return false;
	}
	
	bDashResolved = false;
	bImpactPhase = false;
	bImpactDamageApplied = false;
	bCancelRequested = false;

	Startup();
	return true;
}

void USkill_Boris_Skill_1::Startup()
{
	Super::Startup();
	TriggerCallback(MakeEvent());

	AActor* Avatar = GetAvatarActorFromActorInfo();
	if (!IsValid(Avatar))
	{
		K2_EndAbility();
		return;
	}

	if (!IsValid(DashMontage))
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::Startup] dash montage is not configured"));
		K2_EndAbility();
		return;
	}

	if (!FMath::IsFinite(DashDistance) || !FMath::IsFinite(DashSpeed) || DashDistance <= 0.f || DashSpeed <= 0.f)
	{
		UE_LOG(LogMobaAbilities, Error, 
			TEXT("[USkill_Boris_Skill_1::Startup] invalid dash parameters: DashDistance=%f DashSpeed=%f"), 
			DashDistance, DashSpeed);
		K2_EndAbility();
		return;
	}

	// 冲锋过程中使用的蒙太奇播放速率
	// 至于为什么吗? 没有匹配的蒙太奇, 简单剪了一下, emm...
	const float DashMontageLength = DashMontage->GetPlayLength();
	float DashPlayRate = DashMontageLength * DashSpeed / DashDistance;
	if (!FMath::IsFinite(DashMontageLength) || DashMontageLength <= 0.f || !FMath::IsFinite(DashPlayRate) || DashPlayRate <= 0.f)
	{
		UE_LOG(LogMobaAbilities, Error, 
			TEXT("[USkill_Boris_Skill_1::Startup] invalid dash montage play rate: DashMontageLength=%f DashDistance=%f DashSpeed=%f PlayRate=%f, so PlayRate back to 1.f"), 
			DashMontageLength, DashDistance, DashSpeed, DashPlayRate);
		DashPlayRate = 1.f;
	}

	StopAvatarMovement();
	Avatar->SetActorRotation(FRotator(0.f, DashDirection.Rotation().Yaw, 0.f));

	UAbilityTask_PlayMontageAndWait* DashMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Boris Skill 1 Dash",
		DashMontage,
		DashPlayRate);
	if (!DashMontageTask)
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::Startup] create Dash Montage Task failed"));
		K2_EndAbility();
		return;
	}
	DashMontageTask->ReadyForActivation();

	UAbilityTask_BorisDash* DashTask = UAbilityTask_BorisDash::CreateBorisDash(this, DashDirection, DashDistance, DashSpeed);
	if (!DashTask)
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::Startup] create Dash Task failed"));
		K2_EndAbility();
		return;
	}

	DashTask->OnFinished.AddDynamic(this, &ThisClass::HandleDashFinished);
	DashTask->ReadyForActivation();
}

void USkill_Boris_Skill_1::TriggerAbility()
{
	Super::TriggerAbility();
	TriggerCallback(MakeEvent());
	
	ApplyImpactDamageOnce();
}

void USkill_Boris_Skill_1::Recovery()
{
	Super::Recovery();
	TriggerCallback(MakeEvent());
}

void USkill_Boris_Skill_1::ExitAbility(bool bCanceled)
{
	bImpactPhase = false;
	bDashResolved = true;
	bImpactDamageApplied = true;
	StopAvatarMovement();

	Super::ExitAbility(bCanceled);
	TriggerCallback(MakeEvent());
}

void USkill_Boris_Skill_1::HandleDashFinished(EBorisDashEndReason)
{
	if (bDashResolved || !IsActive())
	{
		return;
	}

	bDashResolved = true;
	StopAvatarMovement();
	StartImpactPhase();
}

void USkill_Boris_Skill_1::StartImpactPhase()
{
	bImpactPhase = true;
	bImpactDamageApplied = false;
	
	UAbilityTask_WaitGameplayEvent* ListenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this,
		CombatTags::Events::AttackConform,
		nullptr,
		false,
		true);
	if (ListenTask)
	{
		ListenTask->EventReceived.AddDynamic(this, &ThisClass::HandleAttackConform);
		ListenTask->ReadyForActivation();
	}

	if (!IsValid(ImpactMontage))
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::StartImpactPhase] Impact montage is not configured"));
		HandleMontageCompleted();
		return;
	}

	UAbilityTask_PlayMontageAndWait* Task = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		"Boris Skill 1 Impact",
		ImpactMontage,
		1.f);
	if (!Task)
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::StartImpactPhase] create Task failed"));
		HandleMontageCompleted();
		return;
	}
	
	Task->OnCompleted.AddDynamic(this, &ThisClass::HandleMontageCompleted);
	Task->OnInterrupted.AddDynamic(this, &ThisClass::HandleMontageInterrupted);
	Task->OnCancelled.AddDynamic(this, &ThisClass::HandleMontageInterrupted);
	Task->ReadyForActivation();
}

void USkill_Boris_Skill_1::HandleAttackConform(FGameplayEventData Event)
{
	if (!IsActive() || !bImpactPhase || bImpactDamageApplied)
	{
		return;
	}

	TriggerAbility();
}

void USkill_Boris_Skill_1::HandleMontageCompleted()
{
	if (!bImpactPhase)
	{
		return;
	}
	
	if (!bImpactDamageApplied)
	{
		TriggerAbility();
	}

	Recovery();

	if (IsActive())
	{
		K2_EndAbility();
	}
}

void USkill_Boris_Skill_1::HandleMontageInterrupted()
{
	bImpactPhase = false;

	if (IsActive() && !bCancelRequested)
	{
		K2_CancelAbility();
	}
}

void USkill_Boris_Skill_1::ApplyImpactDamageOnce()
{
	if (bImpactDamageApplied)
	{
		return;
	}

	bImpactDamageApplied = true;

	AActor* Avatar = GetAvatarActorFromActorInfo();
	const UWorld* World = IsValid(Avatar) ? Avatar->GetWorld() : nullptr;
	if (!IsValid(Avatar) || !World || !Avatar->HasAuthority())
	{
		return;
	}

	if (!DamageEffect)
	{
		UE_LOG(LogMobaAbilities, Error, TEXT("[USkill_Boris_Skill_1::ApplyImpactDamageOnce] DamageEffect is not configured"));
		return;
	}

	TArray<FOverlapResult> Overlaps;
	const FCollisionQueryParams Params(SCENE_QUERY_STAT(BorisSkill1Impact), false, Avatar);
	World->OverlapMultiByChannel(Overlaps, Avatar->GetActorLocation(), FQuat::Identity, ECC_Pawn,
		FCollisionShape::MakeSphere(FMath::Max(ImpactRadius, 0.f)), Params);

	TSet<AActor*> Damaged; // 避免重复造成伤害
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Other = Overlap.GetActor();
		if (!IsValid(Other) || Other == Avatar || Damaged.Contains(Other))
		{
			continue;
		}

		// TODO 之后换成实际的判断
		if (!Other->ActorHasTag(FName(TEXT("Enemy"))))
		{
			continue;
		}

		if (!UMobaBlueprintFunctionLibrary::IsAlive(Other))
		{
			continue;
		}

		Damaged.Add(Other);
		UMobaBlueprintFunctionLibrary::ApplyDamage_Base(Avatar, Other, DamageEffect, GetAbilityLevel());
	}
}

void USkill_Boris_Skill_1::StopAvatarMovement() const
{
	ACharacter* Character = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	if (!IsValid(Character))
	{
		return;
	}

	Character->ConsumeMovementInputVector();
	if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
	{
		Movement->StopMovementImmediately();
		Movement->Velocity = FVector::ZeroVector;
		Movement->ClearAccumulatedForces();
	}
}
