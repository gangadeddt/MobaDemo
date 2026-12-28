#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "MobaBaseCharacter.h"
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
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual UMobaBaseAttributeSet* GetAttributeSet() const override;
	virtual void HandleOutOfHealth(AActor* Killer, AActor* Target) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Defaults|Camera")
	float SpringArmLength {1200.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Defaults|Camera")
	FRotator DefaultArmRotation {-45.f, 0.f, 0.f};
	
private:
	void BindEvents();
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
};
