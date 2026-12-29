#include "Utils/MobaCombatUtils.h"

#include "MobaCombatCore.h"
#include "MobaCombatTags.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"

UNavigationPath* MobaCombatUtils::FindPath(UObject* WorldContext, const FVector& StartLocation, const FVector& EndLocation)
{
	if (!IsValid(WorldContext) ||
		StartLocation.ContainsNaN() ||
		EndLocation.ContainsNaN())
	{
		UE_LOG(LogMobaCombatCore, Warning, TEXT("[MobaCombatUtils::FindPath] 参数不合法"));
		return nullptr;
	}
	
	return UNavigationSystemV1::FindPathToLocationSynchronously(WorldContext, StartLocation, EndLocation);
}

