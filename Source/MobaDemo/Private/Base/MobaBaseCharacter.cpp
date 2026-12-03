#include "Base/MobaBaseCharacter.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"

AMobaBaseCharacter::AMobaBaseCharacter()
{
	bReplicates = true;
	SetReplicatingMovement(true);
}

UAbilitySystemComponent* AMobaBaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

