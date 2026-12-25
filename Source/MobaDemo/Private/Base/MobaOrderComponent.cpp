#include "Base/MobaOrderComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Base/MobaBaseCharacter.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"
#include "Tags/StateTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UMobaOrderComponent::UMobaOrderComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.f;
}

void UMobaOrderComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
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
	LastMoveSendTime = -1.0;
	LastChaseSendTime = -1.0;
	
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

void UMobaOrderComponent::NotifyOnAttackConfirmed()
{
	AMobaBaseCharacter* Character = GetCharacter();
	if (!Character) return;
	
	const double Now = GetWorld()->GetTimeSeconds();
	const double AttackStart = PendingAttackStart > 0.0 ? PendingAttackStart : Now;
	NextAttackTime = AttackStart + UMobaBlueprintFunctionLibrary::GetAttackInterval(Character);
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
	
	const double Now = GetWorld()->GetTimeSeconds();
	
	if (Order.Type == EMobaOrderType::MoveToLocation)
	{
		const AMobaBaseCharacter* Character = GetCharacter();
		if (!Character) return;
		
		FVector ToTarget = Order.Location - Character->GetActorLocation();
		ToTarget.Z = 0.f;
		if (LastMoveSendTime >= 0.0 && ToTarget.Length() <= Character->GetRadius())
		{
			return;
		}
		
		if (Now - LastMoveSendTime < 0.1)
		{
			return;
		}
		LastMoveSendTime = Now;
		
		MoveToLocation();
		return;
	}
	
	if (Order.Type == EMobaOrderType::MoveAndAttack)
	{
		MoveAndAttack();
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

void UMobaOrderComponent::MoveAndAttack()
{
	AMobaBaseCharacter* Character = GetCharacter();
	if (!UMobaBlueprintFunctionLibrary::IsAlive(Character))
	{
		ClearOrder();
		return;
	}
	
	if (!Order.Target.IsValid())
	{
		ClearOrder();
		return;
	}
	
	AActor* Target = Order.Target.Get();
	if (!UMobaBlueprintFunctionLibrary::IsAlive(Target))
	{
		ClearOrder();
		return;
	}
	
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Character);
	const bool bAttacking = ASC && (
		ASC->HasMatchingGameplayTag(FGameplayTag(State::Gameplay::AttackWindup)) ||
		ASC->HasMatchingGameplayTag(FGameplayTag(State::Gameplay::AttackBackswing)));
	
	if (bAttacking) return;
	
	const double Now = GetWorld()->GetTimeSeconds();
	const float EdgeDistance = UMobaBlueprintFunctionLibrary::GetEdgeDistance(GetCharacter(), Target);
	if (EdgeDistance <= 1.f)
	{
		if (Now < NextAttackTime) return;
		FGameplayEventData Payload;
		Payload.OptionalObject = Target;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetCharacter(), AbilityTags::Base::Attack, Payload);
		PendingAttackStart = Now;
		return;
	}
		
	if (Now - LastChaseSendTime < 0.1) return;
	LastChaseSendTime = Now;
	const FVector Start = GetCharacter()->GetActorLocation();
	const FVector Direction = Target->GetActorLocation() - Start;
	Order.Location = Start + Direction.GetSafeNormal2D() * (EdgeDistance + GetCharacter()->GetRadius());
	MoveToLocation();
}
