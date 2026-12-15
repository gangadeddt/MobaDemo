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
	
private:
	void BindEvents();
	virtual void HandleOutOfHealth(AActor* Killer, AActor* Target) override;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UMobaBaseAttributeSet> AttributeSet;
};
