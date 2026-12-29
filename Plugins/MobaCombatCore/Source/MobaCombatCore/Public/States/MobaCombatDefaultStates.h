#pragma once

#include "MobaCombatState.h"
#include "MobaCombatStateMachine.h"

/**
 * Idle
 */
class MOBACOMBATCORE_API FMobaCombatState_Idle final : public FMobaCombatState
{
public:
	virtual FGameplayTag GetStateTag() const override;
};

/**
 * Locomotion
 */
class MOBACOMBATCORE_API FMobaCombatState_Locomotion final : public FMobaCombatState
{
public:
	virtual FGameplayTag GetStateTag() const override;
	virtual void Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request) override;
	virtual void Exit(FMobaCombatStateMachine& StateMachine) override;
	virtual bool HandleLocomotionEvent(FMobaCombatStateMachine& StateMachine, const FMobaCombatEvent_Locomotion& Event) override;
};

/**
 * Action
 */
class MOBACOMBATCORE_API FMobaCombatState_Action final : public FMobaCombatState
{
public:
	virtual FGameplayTag GetStateTag() const override;
	virtual void Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request) override;
	virtual void Exit(FMobaCombatStateMachine& StateMachine) override;
};

/**
 * Dead
 */
class MOBACOMBATCORE_API FMobaCombatState_Dead final : public FMobaCombatState
{
public:
	virtual FGameplayTag GetStateTag() const override;
	virtual void Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request) override;
	virtual void Exit(FMobaCombatStateMachine& StateMachine) override;
};
