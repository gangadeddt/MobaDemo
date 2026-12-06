#include "Base/MobaBaseCharacter.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaOrderComponent.h"
#include "Components/CapsuleComponent.h"
#include "Player/MobaPlayerState.h"

AMobaBaseCharacter::AMobaBaseCharacter()
{
	bReplicates = true;
	SetReplicatingMovement(true);
	
	OrderComponent = CreateDefaultSubobject<UMobaOrderComponent>("Order Component");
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

bool AMobaBaseCharacter::IsAlive() const
{
	return true; // TODO 子类根据情况覆写
}

float AMobaBaseCharacter::GetAttackRange() const
{
	return 0;
}

void AMobaBaseCharacter::SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location)
{
	OrderComponent->SetOrder(Type, Target, Location);
}

