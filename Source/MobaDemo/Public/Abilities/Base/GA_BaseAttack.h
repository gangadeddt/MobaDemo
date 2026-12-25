#pragma once

#include "CoreMinimal.h"
#include "Abilities/MobaBaseAbility.h"
#include "GA_BaseAttack.generated.h"

class UAbilityTask_WaitGameplayEvent;
class UAbilityTask_PlayMontageAndWait;

UCLASS()
class MOBADEMO_API UGA_BaseAttack : public UMobaBaseAbility
{
	GENERATED_BODY()
	
public:
	UGA_BaseAttack();
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Anim")
	TObjectPtr<UAnimMontage> AttackMontage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameplayEffect")
	TSubclassOf<UGameplayEffect> ApplyDamageEffect;
	
private:
	TWeakObjectPtr<AActor> Target;
	float AnimRate = 1.f;
	
	UFUNCTION()
	void OnAttackConfirm(FGameplayEventData Payload);
	
	bool HandleMontage();
};
