#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MobaBaseCharacter.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "MobaHeroBase.generated.h"

class UGameplayAbility;
class UCameraComponent;
class USpringArmComponent;
/**
 * 英雄单位的基类
 */
UCLASS()
class MOBADEMO_API AMobaHeroBase : public AMobaBaseCharacter
{
	GENERATED_BODY()

public:
	AMobaHeroBase();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void OnRep_Controller() override;
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual UMobaBaseAttributeSet* GetAttributeSet() const override;
	virtual float GetAttackRange() const override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Defaults|Camera")
	float SpringArmLength {1200.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Defaults|Camera")
	FRotator DefaultArmRotation {-45.f, 0.f, 0.f};
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
	/// 在英雄单位的基类中配置技能
	// 被动技能
	UPROPERTY(EditDefaultsOnly, Category = "Hero|Abilities", meta = (DisplayName = "被动技能"))
	TSubclassOf<UGameplayAbility> PassiveAbility;
	
	// 主动技能 1
	UPROPERTY(EditDefaultsOnly, Category = "Hero|Abilities", meta = (DisplayName = "技能 1"))
	TSubclassOf<UGameplayAbility> ActiveAbility_1;
	
	// 主动技能 2
	UPROPERTY(EditDefaultsOnly, Category = "Hero|Abilities", meta = (DisplayName = "技能 2"))
	TSubclassOf<UGameplayAbility> ActiveAbility_2;
	
	// 主动技能 3
	UPROPERTY(EditDefaultsOnly, Category = "Hero|Abilities", meta = (DisplayName = "技能 3"))
	TSubclassOf<UGameplayAbility> ActiveAbility_3;
	
	// 大招
	UPROPERTY(EditDefaultsOnly, Category = "Hero|Abilities", meta = (DisplayName = "大招"))
	TSubclassOf<UGameplayAbility> UniqueAbility;
	
};
