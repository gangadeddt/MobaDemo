#include "MobaCombatIntent.h"

#include "MobaCombatTags.h"

bool FMobaCombatIntent::IsValid() const
{
	if (Type == CombatTags::Intent::AttackTarget)
	{
		return CombatTagIsValid(Type) && Target.IsValid();
	}
	
	return CombatTagIsValid(Type);
}

FMobaCombatIntent FMobaCombatIntent::MoveToLocation(const FVector& InLocation)
{
	FMobaCombatIntent Intent;
	
	Intent.Type = CombatTags::Intent::MoveToLocation;
	Intent.Location = InLocation;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::AttackTarget(AActor* InTarget, const FGameplayTag& ActionType)
{
	FMobaCombatIntent Intent;
	
	Intent.Type = CombatTags::Intent::AttackTarget;
	Intent.Target = InTarget;
	Intent.ActionType = ActionType;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::ToDeath()
{
	FMobaCombatIntent Intent;
	
	Intent.Type = CombatTags::Intent::ToDeath;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::Revive()
{
	FMobaCombatIntent Intent;
	
	Intent.Type = CombatTags::Intent::Revive;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::Casting(const FGameplayTag& ActionType, AActor* Target, const FVector& Location,
	const FVector& Direction)
{
	FMobaCombatIntent Intent;
	
	Intent.Type = CombatTags::Intent::Casting;
	Intent.ActionType = ActionType;
	Intent.Target = Target;
	Intent.Location = Location;
	Intent.Direction = Direction;
	
	return Intent;
}

