#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MobaBaseInterface.h"
#include "GameFramework/Character.h"
#include "MobaBaseCharacter.generated.h"

class UMobaBaseTargetingPort;
class UMobaCombatCharacterLocomotionPort;
class UMobaCombatComponent;
class UMobaUnitInitComponent;
class UMobaStartupComponent;
class UMobaBaseWidgetComponent;
class UMobaAttributeRegisterComponent;
enum class EMobaOrderType : uint8;
class UMobaOrderComponent;
class UMobaBaseAttributeSet;
class UAttributeSet;
class UGameplayAbility;

UCLASS()
class MOBADEMO_API AMobaBaseCharacter : 
	public ACharacter,
	public IAbilitySystemInterface,
	public IMobaBaseInterface
{
	GENERATED_BODY()

public:
	AMobaBaseCharacter();
	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual float GetRadius() const override;
	virtual UMobaBaseAttributeSet* GetAttributeSet() const override;
	virtual bool IsAlive() const override;
	virtual float GetAttackRange() const override;
	virtual UMobaAttributeRegisterComponent* GetRegisterComponent() override;
	virtual void HandleOutOfHealth(AActor* Killer, AActor* Target) override;
	virtual float GetAttackSpeed() const override;
	virtual UMobaOrderComponent* GetOrderComponent() const override;
	void SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location);
	
	UMobaCombatComponent* GetCombatComponent() const { return CombatComponent; }
	UMobaCombatCharacterLocomotionPort* GetLocomotionPort() const { return CombatLocomotionPort; }
	
protected:
	void InitActions();
	
	/** 已变更为组件实现
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "基础攻击"))
	TSubclassOf<UGameplayAbility> BaseAttack;

	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "移动"))
	TSubclassOf<UGameplayAbility> BaseMove;
	*/
	
	/** 已迁移至 UMobaUnitInitComponent 组件
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "属性数据表"))
	TObjectPtr<UCurveTable> AttributeCurveTable;
	
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "ID"))
	int32 ID; // 属性表中的唯一标识
	
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "单位数据表"))
	FDataTableRowHandle UnitRow;
	
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "初始化属性等级"))
	int32 InitLevel = 1.f;
	
	UPROPERTY(VisibleAnywhere, Category = "Moba Startup Component")
	TObjectPtr<UMobaStartupComponent> StartupComponent;
	*/
	
	UPROPERTY(VisibleAnywhere, Category = "Moba Order")
	TObjectPtr<UMobaOrderComponent> OrderComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Moba Register")
	TObjectPtr<UMobaAttributeRegisterComponent> AttributeRegisterComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Moba Widget")
	TObjectPtr<UMobaBaseWidgetComponent> WidgetComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Moba Init Component")
	TObjectPtr<UMobaUnitInitComponent> UnitInitComponent;
	
	// ~Start MobaCombatCore
	
	UPROPERTY(VisibleAnywhere, Category = "Mobat Combat Component")
	TObjectPtr<UMobaCombatComponent> CombatComponent;
	
	UPROPERTY(VisibleAnywhere, Category = "Mobat Combat Port")
	TObjectPtr<UMobaCombatCharacterLocomotionPort> CombatLocomotionPort;
	
	UPROPERTY(VisibleAnywhere, Category = "Mobat Combat Port")
	TObjectPtr<UMobaBaseTargetingPort> TargetingPort;
	
	// ~End MobaCombatCore
};
