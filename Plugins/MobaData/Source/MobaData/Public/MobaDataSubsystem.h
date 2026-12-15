#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MobaDataSubsystem.generated.h"

class UAbilitySystemComponent;
struct FMobaUnitRow;
struct FMobaDataConfig;
/**
 * 数据管理子系统
 */
UCLASS()
class MOBADATA_API UMobaDataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	void Configure(const FMobaDataConfig& InConfig);
	
	UFUNCTION(BlueprintCallable, Category = "MobaData")
	bool InitUnit(AActor* UnitActor, const FDataTableRowHandle& UnitRow, int32 Level = 1);
	
	UFUNCTION(BlueprintPure, Category = "MobaData")
	TOptional<FDataTableRowHandle> FindUnitRowByID(int32 ID) const;
	
	UFUNCTION(BlueprintPure, Category = "MobaData")
	TOptional<FDataTableRowHandle> FindUnitRowByName(FName UnitName) const;
	
	UFUNCTION(BlueprintPure, Category = "MobaData")
	TOptional<FDataTableRowHandle> FindUnitRowByClass(const UClass* UnitClass) const;
	
private:
	bool InitAttributes(UAbilitySystemComponent* ASC, FName GroupName, int32 Level);
	bool ValidateData() const;
	// 分开实现好像更安全一点
	[[deprecated]] TOptional<FDataTableRowHandle> FindUnitRowImpl(int32 ID = INDEX_NONE, FName UnitName = NAME_None, const UClass* UnitClass = nullptr) const;
	
	UPROPERTY(Transient)
	TObjectPtr<UDataTable> UnitTable;
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<UCurveTable>> AttributeTables;
	
	TArray<FSoftObjectPath> RegisteredPaths; // 注册的路径
	
	bool bConfigured = false; // 是否已完成配置
};
