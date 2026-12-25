#pragma once
#include "MobaCombatIntent.h"

/**
 * 意图存储容器
 */
class MOBACOMBATCORE_API FMobaCombatIntentStore
{
public:
	const FMobaCombatIntent& GetIntent() const { return PersistentIntent; }
	void SetIntent(const FMobaCombatIntent& Intent) { PersistentIntent = Intent; }
	void ClearIntent() { PersistentIntent = {}; }
	
private:
	FMobaCombatIntent PersistentIntent;
};
