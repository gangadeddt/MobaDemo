#pragma once

#include "GameplayTagContainer.h"
#include "Math/Vector.h"
#include "CoreTypes.h"
#include "UObject/WeakObjectPtr.h"

enum class EMobaCombatCastType
{
	Directivity,
	NonDirectivity,
};

struct MOBACOMBATCORE_API FMobaCombatCommand
{
	FGameplayTag Type;
	FVector Location = FVector::ZeroVector;
	FVector Direction = FVector::ZeroVector;
	TWeakObjectPtr<AActor> Target = nullptr;
	FGameplayTag ActionType;
	uint32 ClientSequence = 0;
	
	// ~start 默认命令的工厂函数
	
	static FMobaCombatCommand MoveTo(const FVector& InLocation, uint32 InClientSequence = 0);
	static FMobaCombatCommand Stop();
	static FMobaCombatCommand Attack(AActor* InTarget, const FGameplayTag& ActionType, uint32 InClientSequence = 0);
	static FMobaCombatCommand Death();
	static FMobaCombatCommand Revive();
	static FMobaCombatCommand Cast(const FGameplayTag& InActionType, AActor* InTarget = nullptr, 
		const FVector& InLocation = FVector::ZeroVector, const FVector& InDirection = FVector::ZeroVector
		, uint32 InClientSequence = 0);
	
	// ~end 默认命令的工厂函数
};