#pragma once

#include "GameplayTagContainer.h"
#include "Math/Vector.h"
#include "UObject/WeakObjectPtr.h"

/**
 * 某次命令产生的对于意图
 */
struct MOBACOMBATCORE_API FMobaCombatIntent
{
	FGameplayTag Type;
	FVector Location = FVector::ZeroVector;
	TWeakObjectPtr<AActor> Target;
	
	bool IsValid() const;
	
	// ~Start 默认意图的工厂函数
	static FMobaCombatIntent MoveToLocation(const FVector& InLocation);
	static FMobaCombatIntent AttackTarget(AActor* InTarget);
	static FMobaCombatIntent ToDeath();
	static FMobaCombatIntent Revive();
	// ~End 默认意图的工厂函数
};