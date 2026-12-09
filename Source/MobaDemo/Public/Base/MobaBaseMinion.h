#pragma once

#include "CoreMinimal.h"
#include "MobaBaseCharacter.h"
#include "MobaBaseMinion.generated.h"

UCLASS()
class MOBADEMO_API AMobaBaseMinion : public AMobaBaseCharacter
{
	GENERATED_BODY()

public:
	AMobaBaseMinion();
	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UMobaBaseAttributeSet* GetAttributeSet() const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Attributes")
	float StartupSpeed {100.f};

	UPROPERTY(EditDefaultsOnly, Category = "Attributes")
	float StartupAttackRange {125.f};
	
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UMobaBaseAttributeSet> AttributeSet;
	
	void Startup();
};
