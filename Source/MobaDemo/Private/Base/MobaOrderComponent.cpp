#include "Base/MobaOrderComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Base/MobaBaseCharacter.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UMobaOrderComponent::UMobaOrderComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}

void UMobaOrderComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                        FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	HandleOrder();
}

void UMobaOrderComponent::SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location)
{
	const AMobaBaseCharacter* Character = GetCharacter();
	if (!Character || !Character->IsAlive())
	{
		ClearOrder();
		return;
	}
	
	Order.Type = Type;
	Order.Target = Target;
	Order.Location = Location;
	
	HandleOrder();
}

void UMobaOrderComponent::ClearOrder()
{
	Order.Type = EMobaOrderType::None;
}

const FMobaOrder& UMobaOrderComponent::GetOrder() const
{
	return Order;
}

AMobaBaseCharacter* UMobaOrderComponent::GetCharacter() const
{
	return Cast<AMobaBaseCharacter>(GetOwner());
}

bool UMobaOrderComponent::HasOrder() const
{
	return Order.Type != EMobaOrderType::None;
}

void UMobaOrderComponent::HandleOrder()
{
	if (!HasOrder()) return;
	
	if (Order.Type == EMobaOrderType::MoveToLocation)
	{
		MoveToLocation();
		return;
	}
	
	if (Order.Type == EMobaOrderType::AttackTarget)
	{
		if (!Order.Target.IsValid())
		{
			ClearOrder();
			return;
		}
		
		AActor* Target = Order.Target.Get();
		const float EdgeDistance = UMobaBlueprintFunctionLibrary::GetEdgeDistance(GetCharacter(), Target);
		if (EdgeDistance <= 1.f)
		{
			FGameplayEventData Payload;
			Payload.OptionalObject = Target;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetCharacter(), AbilityTags::Base::Attack, Payload);
			return;
		}
		
		const FVector Start = GetCharacter()->GetActorLocation();
		const FVector Direction = Target->GetActorLocation() - Start;
		Order.Location = Start + Direction.GetSafeNormal2D() * (EdgeDistance + GetCharacter()->GetRadius());
		MoveToLocation();
		return;
	}
}

void UMobaOrderComponent::MoveToLocation()
{
	FGameplayEventData Payload;
	FGameplayAbilityTargetDataHandle TargetDataHandle;
	FGameplayAbilityTargetData_LocationInfo* LocationInfo = new FGameplayAbilityTargetData_LocationInfo();
	LocationInfo->TargetLocation.LocationType = EGameplayAbilityTargetingLocationType::LiteralTransform;
	LocationInfo->TargetLocation.LiteralTransform.SetLocation(Order.Location);
	TargetDataHandle.Add(LocationInfo);
	Payload.TargetData = TargetDataHandle;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetCharacter(), AbilityTags::Base::Move, Payload);
}
