#include "Components/MobaBaseTargetingPort.h"

#include "Base/MobaBaseCharacter.h"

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
