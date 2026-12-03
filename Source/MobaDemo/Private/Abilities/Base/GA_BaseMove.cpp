#include "Abilities/Base/GA_BaseMove.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Abilities/Tasks/AbilityTask_MoveToLocation.h"
#include "Base/MobaBaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UGA_BaseMove::UGA_BaseMove()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Move).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
}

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
	
	AMobaPlayerState* PS = Character->GetPlayerState<AMobaPlayerState>();
	if (!IsValid(PS))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	
	FVector TargetLocation = PS->CacheHit.Location;
	TargetLocation.Z = Character->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	PS->bIsMove = true;
	// 角色转向
	UMobaBlueprintFunctionLibrary::RotateActorFaceToTarget(Character, TargetLocation);
	const UMobaBaseAttributeSet* AttributeSet = PS->GetAttributeSet();
	const float Duration = FMath::SafeDivide(FVector::Dist(TargetLocation, Character->GetActorLocation()), AttributeSet->GetSpeed());
	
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
	const AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (!IsValid(Character)) return;
	if (AMobaPlayerState* PS = Character->GetPlayerState<AMobaPlayerState>())
	{
		PS->bIsMove = false;
	}
}
