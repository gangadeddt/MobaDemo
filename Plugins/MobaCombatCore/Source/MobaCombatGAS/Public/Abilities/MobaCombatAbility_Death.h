#pragma once

#include "CoreMinimal.h"
#include "MobaCombatAbility_Base.h"
#include "MobaCombatAbility_Death.generated.h"

UCLASS()
class MOBACOMBATGAS_API UMobaCombatAbility_Death : public UMobaCombatAbility_Base
{
	GENERATED_BODY()
	
public:
	virtual FGameplayTag GetActionType() const override;
	virtual EMobaCombatStartActionResult_Action StartAction(const FMobaCombatRequest_Action& Request) override;
	
protected:
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void Startup() override;
	virtual void ExitAbility(bool bCanceled) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Combat|Ability")
	TObjectPtr<UAnimMontage> DeathMontage;
};
