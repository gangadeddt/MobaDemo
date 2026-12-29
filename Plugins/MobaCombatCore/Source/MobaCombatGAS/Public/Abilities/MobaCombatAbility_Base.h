#pragma once

#include "Abilities/GameplayAbility.h"
#include "Ports/MobaCombatActionPort.h"
#include "MobaCombatAbility_Base.generated.h"

/**
 * Moba 主动技能的能力基类
 */
UCLASS()
class MOBACOMBATGAS_API UMobaCombatAbility_Base : public UGameplayAbility, public IMobaCombatPort_Action
{
	GENERATED_BODY()
	
public:
	UMobaCombatAbility_Base();
	virtual EMobaCombatActionPhase GetCurrentState() const override { return CurrentState; }
	virtual FGameplayTag GetActionType() const override;
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) override;
	virtual void CancelAction() override;
	virtual void SetEventCallback(const FMobaCombatEventCallback_Action& Callback) override;
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);
	virtual void Startup();
	virtual void TriggerAbility();
	virtual void Recovery();
	virtual void ExitAbility(bool bCanceled);
	virtual FMobaCombatEvent_Action MakeEvent() const;
	void TriggerCallback(const FMobaCombatEvent_Action& Event) const;
	
private:
	EMobaCombatActionPhase CurrentState = EMobaCombatActionPhase::None;
	TArray<FMobaCombatEventCallback_Action> Callbacks;
};
