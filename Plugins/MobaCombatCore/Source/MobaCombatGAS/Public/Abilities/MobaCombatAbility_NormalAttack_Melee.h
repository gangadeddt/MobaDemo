#pragma once

#include "CoreMinimal.h"
#include "MobaCombatAbility_Base.h"
#include "MobaCombatAbility_NormalAttack_Melee.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAttackConfirm, AActor*, Insigator, AActor*, Target);

/**
 * 近战普通攻击
 */
UCLASS()
class MOBACOMBATGAS_API UMobaCombatAbility_NormalAttack_Melee : public UMobaCombatAbility_Base
{
	GENERATED_BODY()
	
public:
	UMobaCombatAbility_NormalAttack_Melee();
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) override;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttackConfirm OnAttackConfirm;
	
protected:
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void Startup() override;
	virtual void TriggerAbility() override;
	virtual void Recovery() override;
	virtual void ExitAbility(bool bCanceled) override;
	virtual void TriggerCallbackByPhase(const EMobaCombatActionPhase& Phase) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Combat|Ability")
	TObjectPtr<UAnimMontage> AttackMontage;
	
private:
	
	UFUNCTION()
	void HandleAttackConform(FGameplayEventData Payload);
	
	TWeakObjectPtr<AActor> Target;
};
