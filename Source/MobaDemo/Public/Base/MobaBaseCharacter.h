#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "MobaBaseCharacter.generated.h"

class UGameplayAbility;

UCLASS()
class MOBADEMO_API AMobaBaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category = "Base|Attributes")
	float GetSpeed() const;
	
	UFUNCTION(BlueprintCallable, Category = "Base|Attributes")
	void SetSpeed(float S);
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "基础攻击"))
	TSubclassOf<UGameplayAbility> BaseAttack;

	UPROPERTY(EditDefaultsOnly, Category = "Base|Abilities", meta = (DisplayName = "移动"))
	TSubclassOf<UGameplayAbility> BaseMove;
	
	// TODO 改成AttributeSet
	UPROPERTY(EditAnywhere, Category = "Base|Attributes")
	float Speed {0.f};
};
