#pragma once

#include "CoreMinimal.h"
#include "Abilities/MobaBaseAbility.h"
#include "GA_BaseMove.generated.h"

class UAbilityTask_Repeat;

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
	UPROPERTY()
	TObjectPtr<UAbilityTask_Repeat> StepTask;
	
	FHitResult Hit;
	
	bool bHaveTarget {false};
	
	UFUNCTION()
	void OnTargetLocationReached();
	
	UFUNCTION()
	void OnStep(int32 ActionNumber);
};
