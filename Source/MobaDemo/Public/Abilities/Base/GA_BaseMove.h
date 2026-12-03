#pragma once

#include "CoreMinimal.h"
#include "Abilities/MobaBaseAbility.h"
#include "GA_BaseMove.generated.h"

UCLASS()
class MOBADEMO_API UGA_BaseMove : public UMobaBaseAbility
{
	GENERATED_BODY()
	
public:
	UGA_BaseMove();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnTargetLocationReached_BP();
	
private:
	UFUNCTION()
	void OnTargetLocationReached();
};
