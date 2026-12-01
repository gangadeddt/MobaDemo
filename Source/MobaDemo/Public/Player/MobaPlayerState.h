#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "MobaPlayerState.generated.h"

class UMobaHeroAbilitySystemComponent;

UCLASS()
class MOBADEMO_API AMobaPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AMobaPlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Player")
	TObjectPtr<UMobaHeroAbilitySystemComponent> AbilitySystemComponent;
};
