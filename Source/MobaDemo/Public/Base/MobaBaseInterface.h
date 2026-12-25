#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MobaBaseInterface.generated.h"

class UMobaOrderComponent;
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
	virtual float GetRadius() const { return 0.f; };
	
	// 获取属性集
	UFUNCTION(BlueprintCallable)
	virtual UMobaBaseAttributeSet* GetAttributeSet() const { return nullptr; };
	
	// 是否存活
	UFUNCTION(BlueprintCallable)
	virtual bool IsAlive() const { return false; };
	
	// 获取攻击半径
	UFUNCTION(BlueprintCallable)
	virtual float GetAttackRange() const { return 0.f; };
	
	UFUNCTION(BlueprintCallable)
	virtual UMobaAttributeRegisterComponent* GetRegisterComponent() { return nullptr; };
	
	UFUNCTION()
	virtual void HandleOutOfHealth(AActor* Killer, AActor* Target) {};
	
	UFUNCTION(BlueprintCallable)
	virtual float GetAttackSpeed() const { return 0.1f; };
	
	UFUNCTION(BlueprintCallable)
	virtual UMobaOrderComponent* GetOrderComponent() const { return nullptr; }
};
