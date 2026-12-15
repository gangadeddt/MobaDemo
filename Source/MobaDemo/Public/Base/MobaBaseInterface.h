#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MobaBaseInterface.generated.h"

class UMobaBaseWidgetComponent;
class UMobaAttributeRegisterComponent;
class UMobaBaseAttributeSet;

UINTERFACE(BlueprintType, NotBlueprintable)
class UMobaBaseInterface : public UInterface
{
	GENERATED_BODY()
};

class MOBADEMO_API IMobaBaseInterface
{
	GENERATED_BODY()

public:
	// 获取当前对象的半径
	UFUNCTION(BlueprintCallable)
	virtual float GetRadius() const = 0;
	
	// 获取属性集
	UFUNCTION(BlueprintCallable)
	virtual UMobaBaseAttributeSet* GetAttributeSet() const = 0;
	
	// 是否存活
	UFUNCTION(BlueprintCallable)
	virtual bool IsAlive() const = 0;
	
	// 获取攻击半径
	UFUNCTION(BlueprintCallable)
	virtual float GetAttackRange() const = 0;
	
	virtual UMobaAttributeRegisterComponent* GetRegisterComponent() = 0;
	
	UFUNCTION()
	virtual void HandleOutOfHealth(AActor* Killer, AActor* Target) = 0;
};
