#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MobaBaseInterface.h"
#include "GameFramework/Character.h"
#include "MobaBaseCharacter.generated.h"

class UMobaStartupComponent;
class UMobaBaseWidgetComponent;
class UMobaAttributeRegisterComponent;
enum class EMobaOrderType : uint8;
class UMobaOrderComponent;
class UMobaBaseAttributeSet;
class UAttributeSet;
class UGameplayAbility;

UCLASS()
class MOBADEMO_API AMobaBaseCharacter : public ACharacter, public IAbilitySystemInterface, public IMobaBaseInterface
{
	GENERATED_BODY()

public:
	AMobaBaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual float GetRadius() const override;
	virtual UMobaBaseAttributeSet* GetAttributeSet() const override;
	virtual bool IsAlive() const override;
	virtual float GetAttackRange() const override;
	virtual UMobaAttributeRegisterComponent* GetRegisterComponent() override;
	void SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location);
	
protected:
	/** 已变更为组件实现
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "基础攻击"))
	TSubclassOf<UGameplayAbility> BaseAttack;

	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "移动"))
	TSubclassOf<UGameplayAbility> BaseMove;
	*/
	
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "属性数据表"))
	TObjectPtr<UCurveTable> AttributeCurveTable;
	
	UPROPERTY(VisibleAnywhere, Category = "Order")
	TObjectPtr<UMobaOrderComponent> OrderComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Register")
	TObjectPtr<UMobaAttributeRegisterComponent> AttributeRegisterComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Widget")
	TObjectPtr<UMobaBaseWidgetComponent> WidgetComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Startup Component")
	TObjectPtr<UMobaStartupComponent> StartupComponent;
};
