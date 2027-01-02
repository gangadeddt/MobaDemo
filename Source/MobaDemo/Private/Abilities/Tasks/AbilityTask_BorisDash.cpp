#include "Abilities/Tasks/AbilityTask_BorisDash.h"

#include "Abilities/GameplayAbility.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UAbilityTask_BorisDash::UAbilityTask_BorisDash()
{
	bTickingTask = true;
}

UAbilityTask_BorisDash* UAbilityTask_BorisDash::CreateBorisDash(UGameplayAbility* OwningAbility, const FVector& InDirection, float InDistance, float InSpeed)
{
	UAbilityTask_BorisDash* Task = NewAbilityTask<UAbilityTask_BorisDash>(OwningAbility);
	Task->Direction = InDirection.GetSafeNormal2D();
	Task->TotalDistance = FMath::Max(InDistance, 0.f);
	Task->Speed = FMath::Max(InSpeed, 0.f);
	return Task;
}

void UAbilityTask_BorisDash::Activate()
{
	Super::Activate();

	if (Direction.IsNearlyZero() || TotalDistance <= 0.f || Speed <= 0.f)
	{
		UE_LOG(LogMobaAbilities, Error, 
			TEXT("[UAbilityTask_BorisDash::Activate] invalid dash parameters (Direction=%s Distance=%.2f Speed=%.2f), ending task"),
			*Direction.ToString(), TotalDistance, Speed);
		Finish(EBorisDashEndReason::Blocked);
		return;
	}
	
	MaxDuration = (TotalDistance / Speed) * 2.f + 0.5f;
}

bool UAbilityTask_BorisDash::IsValidEnemy(const AActor* Actor, const AActor* OwnerActor)
{
	if (!IsValid(Actor) || Actor == OwnerActor)
	{
		return false;
	}

	// TODO 采用实际的判断
	if (!Actor->ActorHasTag(FName(TEXT("Enemy"))))
	{
		return false;
	}

	return UMobaBlueprintFunctionLibrary::IsAlive(Actor);
}

void UAbilityTask_BorisDash::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	if (bFinished)
	{
		return;
	}

	AActor* Avatar = Ability ? Ability->GetAvatarActorFromActorInfo() : nullptr;
	ACharacter* Character = Cast<ACharacter>(Avatar);
	if (!IsValid(Avatar) || !Character)
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UAbilityTask_BorisDash::TickTask] invalid avatar or no authority, ending dash"));
		Finish(EBorisDashEndReason::Blocked);
		return;
	}

	if (!bOriginRecorded)
	{
		bOriginRecorded = true;
		DashOrigin = Character->GetActorLocation();
		Travelled = 0.f;
	}

	ElapsedTime += DeltaTime;
	if (ElapsedTime > MaxDuration)
	{
		UE_LOG(LogMobaAbilities, Warning, 
			TEXT("[UAbilityTask_BorisDash::TickTask] dash timed out after %.2fs (Travelled=%.1f / %.1f), ending dash"), 
			ElapsedTime, Travelled, TotalDistance);
		Finish(EBorisDashEndReason::Blocked);
		return;
	}

	if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
	{
		Movement->Velocity = FVector::ZeroVector;
	}

	const float Remaining = TotalDistance - Travelled;
	if (Remaining <= KINDA_SMALL_NUMBER)
	{
		Finish(EBorisDashEndReason::ReachedDistance);
		return;
	}

	const float Step = FMath::Min(Speed * DeltaTime, Remaining);
	if (Step <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	const UWorld* World = Character->GetWorld();
	if (!World)
	{
		Finish(EBorisDashEndReason::Blocked);
		return;
	}

	const FVector Start = Character->GetActorLocation();
	const FVector End = Start + Direction * Step;

	float CapsuleRadius = 34.f;
	float CapsuleHalfHeight = 88.f;
	if (const UCapsuleComponent* Capsule = Character->GetCapsuleComponent())
	{
		CapsuleRadius = Capsule->GetScaledCapsuleRadius();
		CapsuleHalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	}
	
	// TODO 切换成实际的抓取范围
	const FCollisionShape SweepShape = FCollisionShape::MakeCapsule(
		FMath::Max(CapsuleRadius + 2.f, 1.f),
		FMath::Max(CapsuleHalfHeight + 2.f, 1.f));

	TArray<FHitResult> Hits;
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(BorisDashSweep), false, Avatar);
	World->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Pawn, SweepShape, QueryParams);

	float EnemyTime = -1.f;
	float WallTime = -1.f;
	for (const FHitResult& Hit : Hits)
	{
		const AActor* Other = Hit.GetActor();
		if (!IsValid(Other) || Other == Avatar)
		{
			continue;
		}

		const bool bEnemy = IsValidEnemy(Other, Avatar);
		
		if (Hit.bStartPenetrating && !bEnemy)
		{
			continue;
		}

		if (bEnemy)
		{
			if (EnemyTime < 0.f || Hit.Time < EnemyTime)
			{
				EnemyTime = Hit.Time;
			}
			continue;
		}

		if (Hit.bBlockingHit && Hit.Time > KINDA_SMALL_NUMBER)
		{
			if (WallTime < 0.f || Hit.Time < WallTime)
			{
				WallTime = Hit.Time;
			}
		}
	}

	bool bHasEndReason = false;
	EBorisDashEndReason EndReason = EBorisDashEndReason::ReachedDistance;
	float MoveDistance = Step;

	if (EnemyTime >= 0.f && (WallTime < 0.f || EnemyTime <= WallTime))
	{
		MoveDistance = Step * EnemyTime;
		EndReason = EBorisDashEndReason::HitTarget;
		bHasEndReason = true;
	}
	else if (WallTime >= 0.f)
	{
		MoveDistance = Step * WallTime;
		EndReason = EBorisDashEndReason::Blocked;
		bHasEndReason = true;
	}
	
	FHitResult MoveHit;
	Character->SetActorLocation(Start + Direction * MoveDistance, true, &MoveHit, ETeleportType::None);
	Travelled = FMath::Max(0.f, FVector::DotProduct(Character->GetActorLocation() - DashOrigin, Direction));

	if (!bHasEndReason && MoveHit.bBlockingHit && !MoveHit.bStartPenetrating)
	{
		EndReason = IsValidEnemy(MoveHit.GetActor(), Avatar) ? EBorisDashEndReason::HitTarget : EBorisDashEndReason::Blocked;
		bHasEndReason = true;
	}

	if (bHasEndReason)
	{
		Finish(EndReason);
		return;
	}

	if (Travelled >= TotalDistance - KINDA_SMALL_NUMBER)
	{
		Finish(EBorisDashEndReason::ReachedDistance);
	}
}

void UAbilityTask_BorisDash::Finish(EBorisDashEndReason Reason)
{
	if (bFinished)
	{
		return;
	}

	bFinished = true;

	AActor* Avatar = Ability ? Ability->GetAvatarActorFromActorInfo() : nullptr;
	if (ACharacter* Character = Cast<ACharacter>(Avatar))
	{
		Character->ConsumeMovementInputVector();
		if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
		{
			Movement->StopMovementImmediately();
			Movement->Velocity = FVector::ZeroVector;
			Movement->ClearAccumulatedForces();
		}
	}
	
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		OnFinished.Broadcast(Reason);
	}

	EndTask();
}

void UAbilityTask_BorisDash::OnDestroy(bool bInOwnerFinished)
{
	bFinished = true;
	Super::OnDestroy(bInOwnerFinished);
}
