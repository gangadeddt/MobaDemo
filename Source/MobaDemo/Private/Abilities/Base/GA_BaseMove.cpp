#include "Abilities/Base/GA_BaseMove.h"

#include "Abilities/Tasks/AbilityTask_MoveToLocation.h"
#include "Base/MobaBaseCharacter.h"
#include "Components/CapsuleComponent.h"

void UGA_BaseMove::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (!IsValid(Character))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	
	APlayerController* PlayerController = Cast<APlayerController>(Character->GetController());
	if (!IsValid(PlayerController))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	
	FHitResult Hit;
	if (!PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, Hit))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	
	FVector TargetLocation { Hit.Location.X, Hit.Location.Y, Character->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight() };
	Character->SetSpeed(500.f); // TODO 变更为实际情况
	float Duration = FMath::SafeDivide(FVector::Dist(TargetLocation, Character->GetActorLocation()), Character->GetSpeed());
	
	// TODO 角色的转向

	UAbilityTask_MoveToLocation* MoveTask = UAbilityTask_MoveToLocation::MoveToLocation(
		this,
		"MoveTask",
		TargetLocation,
		Duration,
		nullptr,
		nullptr
	);
	
	MoveTask->OnTargetLocationReached.AddDynamic(this, &ThisClass::OnTargetLocationReached);
	MoveTask->OnTargetLocationReached.AddDynamic(this, &ThisClass::OnTargetLocationReached_BP);
	MoveTask->ReadyForActivation();
}

void UGA_BaseMove::OnTargetLocationReached()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
	if (AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo()))
	{
		Character->SetSpeed(0.f);
	}
}
