#pragma once

#include "GameplayTagContainer.h"
#include "MobaCombatTags.h"

class IMobaCombatPort_Targeting;
struct FMobaCombatEvent_Locomotion;
class FMobaCombatIntentStore;
struct FMobaCombatIntent;

struct FMobaCombatPlanDecision
{
	FGameplayTag NextStateTag = MobaCombatTags::None;
	FVector MoveDestination = FVector::ZeroVector;
	bool bHasMoveDestination = false;
	
	// ~Start 工厂函数
	static FMobaCombatPlanDecision MakeDecision(
		const FGameplayTag& Tag, 
		const FVector& Destination = FVector::ZeroVector,
		const bool bHasDestination = false)
	{
		FMobaCombatPlanDecision Decision;
		
		Decision.NextStateTag = Tag;
		Decision.MoveDestination = Destination;
		Decision.bHasMoveDestination = bHasDestination;
		
		return Decision;
	}
	// ~End 工厂函数
};

/**
 * 状态决策
 */
class MOBACOMBATCORE_API FMobaCombatPlanner
{
public:
	// 根据当前的状态决定下一个状态
	FMobaCombatPlanDecision DecideNextState(
		const FGameplayTag& CurrentStateTag,
		FMobaCombatIntentStore& IntentStore,
		const FMobaCombatEvent_Locomotion* LocomotionEvent = nullptr,
		const IMobaCombatPort_Targeting* TargetingPort = nullptr
		) const;
	
private:
	FMobaCombatPlanDecision DecideNextState_Idle(
		FMobaCombatIntentStore& IntentStore,
		const IMobaCombatPort_Targeting* TargetingPort = nullptr
		) const;
	
	FMobaCombatPlanDecision DecideNextState_Locomotion(
		FMobaCombatIntentStore& IntentStore, 
		const FMobaCombatEvent_Locomotion* LocomotionEvent,
		const IMobaCombatPort_Targeting* TargetingPort = nullptr) const;
	
	FMobaCombatPlanDecision DecideNextState_Attack(
		FMobaCombatIntentStore& IntentStore,
		const IMobaCombatPort_Targeting* TargetingPort) const;
	
	FMobaCombatPlanDecision DecideNextState_Action(
		FMobaCombatIntentStore& IntentStore, 
		const IMobaCombatPort_Targeting* TargetingPort) const;
};
