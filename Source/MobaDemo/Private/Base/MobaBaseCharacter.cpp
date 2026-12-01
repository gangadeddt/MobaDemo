#include "Base/MobaBaseCharacter.h"

UAbilitySystemComponent* AMobaBaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

float AMobaBaseCharacter::GetSpeed() const
{
	return Speed;
}

void AMobaBaseCharacter::SetSpeed(float S)
{
	Speed = S;
}

