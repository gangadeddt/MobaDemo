#pragma once

#include "CoreMinimal.h"

class UNavigationPath;

namespace MobaCombatUtils
{
	UNavigationPath* FindPath(UObject* WorldContext, const FVector& StartLocation, const FVector& EndLocation);
}

