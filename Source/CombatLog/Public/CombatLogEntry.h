#pragma once

#include "CoreMinimal.h"
#include "CombatLogEntry.generated.h"

UENUM(BlueprintType)
enum class ECombatLogType : uint8
{
	Log,
	Dialog,
	Kill,
	None
};

USTRUCT(BlueprintType)
struct FCombatLogEntry
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	ECombatLogType Type = ECombatLogType::Log;
	
	UPROPERTY(BlueprintReadWrite)
	float TimeStamp = 0.f;
	
	UPROPERTY(BlueprintReadWrite)
	FString Message;
};
