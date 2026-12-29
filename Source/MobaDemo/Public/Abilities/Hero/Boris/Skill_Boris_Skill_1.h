#pragma once

#include "CoreMinimal.h"
#include "Abilities/MobaCombatAbility_Base.h"
#include "Skill_Boris_Skill_1.generated.h"

/**
 * Boris 技能 1
 */
UCLASS()
class MOBADEMO_API USkill_Boris_Skill_1 : public UMobaCombatAbility_Base
{
	GENERATED_BODY()
	
public:
	virtual FGameplayTag GetActionType() const override;
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) override;

protected:
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	virtual void Startup() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Ability")
	TObjectPtr<UAnimMontage> SkillMontage;
	
private:
	UFUNCTION()
	void HandleAttackConform(FGameplayEventData Event);
};
