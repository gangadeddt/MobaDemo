#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbility.h"
#include "MobaDataTypes.generated.h"

class UGameplayEffect;

/**
 * 能力结构体
 */
USTRUCT(BlueprintType)
struct MOBADATA_API FMobaAbilityEntry
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityID;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftClassPtr<UGameplayAbility> AbilityClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Level = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoActivate = false;
};

/**
 * 配置表行
 */
USTRUCT(BlueprintType)
struct MOBADATA_API FMobaUnitRow : public FTableRowBase
{
	GENERATED_BODY()
	
	using Type_ID = int32; // 与下方 ID 类型保持一致, 方便后续更改
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 ID = 1; // 唯一标识 ID
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText DisplayName; // 局内展示的名称
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName UnitName; // 单位名称, 同样被视为属性初始化的组名, 也需要与 RowName 保持一致
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftObjectPtr<UTexture2D> Icon; // 展示用图像
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftClassPtr<AActor> UnitClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FMobaAbilityEntry> Abilities;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<TSoftClassPtr<UGameplayEffect>> StartupEffects;
};

USTRUCT(BlueprintType)
struct MOBADATA_API FMobaDataConfig
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftObjectPtr<UDataTable> UnitTable;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<TSoftObjectPtr<UCurveTable>> AttributeDefaultTables;
};
