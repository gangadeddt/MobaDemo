#include "MobaCombatAbilitySystemComponent.h"

void UMobaCombatAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);
	
	bReady = 
		AbilityActorInfo.IsValid() &&
		AbilityActorInfo->OwnerActor.IsValid() && 
		AbilityActorInfo->AvatarActor.IsValid();
}

void UMobaCombatAbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	
	if (IsReady())
	{
		for (FGameplayAbilitySpec& SpecAbility : ActivatableAbilities.Items)
		{
			if (const UGameplayAbility* Ability = SpecAbility.Ability;
				Ability && Ability->GetInstancingPolicy() == EGameplayAbilityInstancingPolicy::InstancedPerActor)
			{
				SetAbilityCurrentActorInfo(Ability);
			}
		}
	}
}

void UMobaCombatAbilitySystemComponent::SetAbilityCurrentActorInfo(const UGameplayAbility* Ability) const
{
	
}


