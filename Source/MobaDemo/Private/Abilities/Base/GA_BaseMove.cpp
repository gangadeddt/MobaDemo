#include "Abilities/Base/GA_BaseMove.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Abilities/Tasks/AbilityTask_Repeat.h"
#include "Base/MobaBaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerController.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"

UGA_BaseMove::UGA_BaseMove()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Move).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
	
	FAbilityTriggerData Triggers;
	Triggers.TriggerTag = AbilityTags::Base::Move;
	AbilityTriggers.Add(Triggers);
}

void UGA_BaseMove::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	UE_LOGFMT(LogMobaAbilities, Warning, "要成功啊: {0}", TriggerEventData->EventMagnitude);
	
	const AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (!IsValid(Character))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	const AMobaPlayerController* Controller = Character->GetController<AMobaPlayerController>();
	if (!IsValid(Controller))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	if (!ActorInfo->IsLocallyControlled()) return;
	
	Hit = Controller->CacheHit;
	
	StepTask = UAbilityTask_Repeat::RepeatAction(this, 1.f / 60.f, MAX_int32);
	StepTask->OnPerformAction.AddDynamic(this, &ThisClass::OnStep);
	StepTask->ReadyForActivation();
}

void UGA_BaseMove::OnTargetLocationReached()
{
	if (IsValid(StepTask))
	{
		StepTask->EndTask();
	}
	
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_BaseMove::OnStep(int32 ActionNumber)
{
	AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (!Character)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false); 
		return;
	}
	
	FVector ToTarget = Hit.Location - Character->GetActorLocation();
	ToTarget.Z = 0.f;
	
	if (ToTarget.Length() <= Character->GetRadius())
	{
		OnTargetLocationReached();
		OnTargetLocationReached_BP();
		return;
	}
	
	Character->AddMovementInput(ToTarget.GetSafeNormal(), 1.f);
}