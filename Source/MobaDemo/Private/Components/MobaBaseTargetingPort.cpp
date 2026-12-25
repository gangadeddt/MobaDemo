#include "Components/MobaBaseTargetingPort.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Base/MobaBaseCharacter.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/AbilityTags.h"

UMobaBaseTargetingPort::UMobaBaseTargetingPort()
{
	PrimaryComponentTick.bCanEverTick = false;
}

FMobaCombatReachResult UMobaBaseTargetingPort::QueryBasicAttackReach(AActor* Target) const
{
	const AMobaBaseCharacter* BaseCharacter = Cast<AMobaBaseCharacter>(GetOwner());
	const AMobaBaseCharacter* TargetCharacter = Cast<AMobaBaseCharacter>(Target);
	if (!BaseCharacter || !TargetCharacter)
	{
		return {};
	}
	
	FMobaCombatReachResult Result;
	Result.bTargetIsValid = IsValid(TargetCharacter) && TargetCharacter->IsAlive();
	if (!Result.bTargetIsValid)
	{
		return {};
	}
	
	const FVector StartLocation = BaseCharacter->GetActorLocation();
	const FVector EndLocation = TargetCharacter->GetActorLocation();
	FVector Dir = EndLocation - StartLocation;
	Dir.Z = 0.f;
	float Distance = Dir.Size();
	const float AttackRange = BaseCharacter->GetAttackRange();
	
	Result.bInAttackRange = (Distance - TargetCharacter->GetRadius()) <= AttackRange;
	Distance = Distance - (AttackRange + TargetCharacter->GetRadius()) + BaseCharacter->GetRadius();
	Dir.Normalize();
	if (!Result.bInAttackRange)
	{
		Result.ChaseDestination = StartLocation + Dir * Distance;
	}
	
	return Result;
}

void UMobaBaseTargetingPort::AttackWhenReached(AActor* Target) const
{
	UE_LOG(LogTemp, Warning, TEXT("[UMobaBaseTargetingPort::AttackWhenReached] In"));
	const AMobaBaseCharacter* BaseCharacter = Cast<AMobaBaseCharacter>(GetOwner());
	const IMobaBaseInterface* BaseInterface = Cast<IMobaBaseInterface>(Target);
	if (!BaseCharacter || !BaseCharacter->IsAlive() || !BaseInterface || !BaseInterface->IsAlive())
	{
		UE_LOGFMT(LogMoba, Warning, "[UMobaBaseTargetingPort::AttackWhenReached] Owner: {0}, Target: {1}",
			BaseCharacter == nullptr, BaseInterface == nullptr);
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("[UMobaBaseTargetingPort::AttackWhenReached] Try Active Attack"));
	FGameplayEventData Payload;
	Payload.OptionalObject = Target;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetOwner(), AbilityTags::Base::Attack, Payload);
}

