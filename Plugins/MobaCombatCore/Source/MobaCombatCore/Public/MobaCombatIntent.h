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
	FVector Direction = FVector::ZeroVector;
	TWeakObjectPtr<AActor> Target;
	FGameplayTag ActionType;
	
	bool IsValid() const;
	
	// ~Start 默认意图的工厂函数
	
	static FMobaCombatIntent MoveToLocation(const FVector& InLocation);
	static FMobaCombatIntent AttackTarget(AActor* InTarget, const FGameplayTag& ActionType);
	static FMobaCombatIntent ToDeath();
	static FMobaCombatIntent Revive();
	static FMobaCombatIntent Casting(const FGameplayTag& ActionType, AActor* Target = nullptr, const FVector& Location = FVector::ZeroVector, const FVector& Direction = FVector::ZeroVector);
	
	// ~End 默认意图的工厂函数
};