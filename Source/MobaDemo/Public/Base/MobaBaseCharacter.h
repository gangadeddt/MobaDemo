#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "MobaBaseCharacter.generated.h"

class UMobaBaseAttributeSet;
class UAttributeSet;
class UGameplayAbility;

UCLASS()
class MOBADEMO_API AMobaBaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AMobaBaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "基础攻击"))
	TSubclassOf<UGameplayAbility> BaseAttack;

	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "移动"))
	TSubclassOf<UGameplayAbility> BaseMove;
	
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "属性数据表"))
	TObjectPtr<UCurveTable> AttributeCurveTable;
};
