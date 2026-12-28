#include "MobaCombatIntent.h"

#include "MobaCombatTags.h"

bool FMobaCombatIntent::IsValid() const
{
	if (Type == MobaCombatTags::Intent::AttackTarget)
	{
		return CombatTagIsValid(Type) && Target.IsValid();
	}
	
	return CombatTagIsValid(Type);
}

FMobaCombatIntent FMobaCombatIntent::MoveToLocation(const FVector& InLocation)
{
	FMobaCombatIntent Intent;
	
	Intent.Type = MobaCombatTags::Intent::MoveToLocation;
	Intent.Location = InLocation;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::AttackTarget(AActor* InTarget)
{
	FMobaCombatIntent Intent;
	
	Intent.Type = MobaCombatTags::Intent::AttackTarget;
	Intent.Target = InTarget;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::ToDeath()
{
	FMobaCombatIntent Intent;
	
	Intent.Type = MobaCombatTags::Intent::ToDeath;
	
	return Intent;
}

FMobaCombatIntent FMobaCombatIntent::Revive()
{
	FMobaCombatIntent Intent;
	
	Intent.Type = MobaCombatTags::Intent::Revive;
	
	return Intent;
}
