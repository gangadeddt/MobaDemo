#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MobaUnitInitComponent.generated.h"

/**
 * moba 单位初始化组件
 * 提供统一的初始化方式
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADATA_API UMobaUnitInitComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobaUnitInitComponent();
	
	bool InitializeUnit(); // 使用数据表初始化单位
	
	UFUNCTION(BlueprintCallable, Category = "MobaData")
	TOptional<FDataTableRowHandle> GetUnitRow() const;
	
	UFUNCTION(BlueprintCallable, Category = "MobaData")
	int32 GetID() const;
	
	UFUNCTION(BlueprintCallable, Category = "MobaData")
	FName GetUnitName() const;
	
private:
	UPROPERTY(VisibleAnywhere, Category = "MobaData", meta = (DisplayName = "单位数据表"))
	FDataTableRowHandle UnitRow;
	
	UPROPERTY(EditDefaultsOnly, Category = "MobaData", meta = (DisplayName = "初始化属性等级"))
	int32 InitLevel = 1.f;
	
	bool bInitialized = false;
};
