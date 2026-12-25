#pragma once

#include "GameplayTagContainer.h"
#include "MobaCombatIntent.h"
#include "Ports/MobaCombatLocomotionPort.h"

/**
 * 供外部查看的状态快照
 */
struct MOBACOMBATCORE_API FMobaCombatSnapshot
{
	FGameplayTag StateTag;
	FMobaCombatIntent Intent;
};