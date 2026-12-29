#pragma once

#include "CoreMinimal.h"

struct FGameplayTag;
class UNavigationPath;

namespace MobaCombatUtils
{
	UNavigationPath* FindPath(UObject* WorldContext, const FVector& StartLocation, const FVector& EndLocation);
}

