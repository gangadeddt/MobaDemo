#pragma once

#include "GameplayTagContainer.h"
#include "Math/Vector.h"
#include "CoreTypes.h"
#include "UObject/WeakObjectPtr.h"

struct MOBACOMBATCORE_API FMobaCombatCommand
{
	FGameplayTag Type;
	FVector Location = FVector::ZeroVector;
	TWeakObjectPtr<AActor> Target;
	uint32 ClientSequence = 0;
	
	// ~start 默认命令的工厂函数
	static FMobaCombatCommand MoveTo(const FVector& InLocation, uint32 InClientSequence = 0);
	static FMobaCombatCommand Stop();
	static FMobaCombatCommand Attack(AActor* InTarget, uint32 InClientSequence = 0);
	static FMobaCombatCommand Death();
	static FMobaCombatCommand Revive();
	// ~end 默认命令的工厂函数
};