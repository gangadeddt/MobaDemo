#include "Base/MobaBaseCharacter.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaOrderComponent.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Base/MobaStartupComponent.h"
#include "Components/CapsuleComponent.h"
#include "UI/MobaBaseWidgetComponent.h"

AMobaBaseCharacter::AMobaBaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicatingMovement(true);
	
	OrderComponent = CreateDefaultSubobject<UMobaOrderComponent>("Order Component");
	
	AttributeRegisterComponent = CreateDefaultSubobject<UMobaAttributeRegisterComponent>("Register Component");
	
	WidgetComponent = CreateDefaultSubobject<UMobaBaseWidgetComponent>("Widget Component");
	WidgetComponent->SetupAttachment(GetCapsuleComponent());
	WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	
	StartupComponent = CreateDefaultSubobject<UMobaStartupComponent>("Startup Component");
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
	const UMobaBaseAttributeSet* AttributeSet = GetAttributeSet();
	if (!AttributeSet) return false;
	return AttributeSet->GetHealth() > 0.f;
}

float AMobaBaseCharacter::GetAttackRange() const
{
	const UMobaBaseAttributeSet* AttributeSet = GetAttributeSet();
	if (!AttributeSet) return 0.f;
	return AttributeSet->GetAttackRange();
}

UMobaAttributeRegisterComponent* AMobaBaseCharacter::GetRegisterComponent()
{
	return AttributeRegisterComponent;
}

void AMobaBaseCharacter::SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location)
{
	OrderComponent->SetOrder(Type, Target, Location);
}

