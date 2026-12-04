#include "Base/MobaBaseCharacter.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "Player/MobaPlayerState.h"

AMobaBaseCharacter::AMobaBaseCharacter()
{
	bReplicates = true;
	SetReplicatingMovement(true);
}

UAbilitySystemComponent* AMobaBaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

float AMobaBaseCharacter::GetRadius() const
{
	return GetCapsuleComponent()->GetScaledCapsuleRadius();
}

UMobaBaseAttributeSet* AMobaBaseCharacter::GetAttributeSet() const
{
	return nullptr;
}

bool AMobaBaseCharacter::IsAlive()
{
	return true; // TODO 子类根据情况覆写
}

