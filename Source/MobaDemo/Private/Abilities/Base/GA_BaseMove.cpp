#include "Abilities/Base/GA_BaseMove.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Abilities/Tasks/AbilityTask_Repeat.h"
#include "Base/MobaBaseCharacter.h"
#include "Base/MobaHeroBase.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"
#include "Tags/StateTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UGA_BaseMove::UGA_BaseMove()
{
	SetAssetTags(FGameplayTag(AbilityTags::Base::Move).GetSingleTagContainer());
	ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	bRetriggerInstancedAbility = true;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	NetSecurityPolicy = EGameplayAbilityNetSecurityPolicy::ClientOrServer;
	
	ActivationBlockedTags.AddTag(State::Gameplay::AttackBackswing);
	ActivationBlockedTags.AddTag(State::Gameplay::Death);
	CancelAbilitiesWithTag.AddTag(AbilityTags::Base::Attack);
	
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
	
	if (!TriggerEventData || !TriggerEventData->TargetData.Get(0))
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
	
	End = TriggerEventData->TargetData.Get(0)->GetEndPoint();
	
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
	
	K2_EndAbility();
}

void UGA_BaseMove::OnStep(int32 ActionNumber)
{
	AMobaBaseCharacter* Character = Cast<AMobaBaseCharacter>(GetAvatarActorFromActorInfo());
	if (!Character)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false); 
		return;
	}
	
	FVector ToTarget = End - Character->GetActorLocation();
	ToTarget.Z = 0.f;
	
	if (ToTarget.Length() <= Character->GetRadius())
	{
		OnTargetLocationReached();
		OnTargetLocationReached_BP();
		return;
	}
	
	Character->AddMovementInput(ToTarget.GetSafeNormal(), 1.f);
}