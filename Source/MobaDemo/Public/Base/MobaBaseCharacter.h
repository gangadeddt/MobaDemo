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
	
	UMobaCombatComponent* GetCombatComponent() const { return CombatComponent; }
	UMobaCombatCharacterLocomotionPort* GetLocomotionPort() const { return CombatLocomotionPort; }
	
protected:
	void InitActions();
	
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
