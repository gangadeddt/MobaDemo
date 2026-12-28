#pragma once

#include "GameplayTagContainer.h"
#include "MobaCombatTags.h"

class IMobaCombatPort_Targeting;
struct FMobaCombatEvent_Locomotion;
class FMobaCombatIntentStore;
struct FMobaCombatIntent;

struct FMobaCombatPlanPreInfo
{
	FGameplayTag CurrentStateTag;
	FMobaCombatIntentStore* IntentStore;
	FMobaCombatEvent_Locomotion* LocomotionEvent;
	IMobaCombatPort_Targeting* TargetingPort;
};

struct FMobaCombatPlanDecision
{
	FGameplayTag NextStateTag = MobaCombatTags::None;
	FVector MoveDestination = FVector::ZeroVector;
	bool bHasMoveDestination = false;
	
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
};

/**
 * 状态决策
 */
class MOBACOMBATCORE_API FMobaCombatPlanner
{
public:
	// 根据当前的状态决定下一个状态
	FMobaCombatPlanDecision DecideNextState(FMobaCombatPlanPreInfo& Info) const;
	
private:
	// ~Start Top State
	
	FMobaCombatPlanDecision DecideNextState_Idle(FMobaCombatPlanPreInfo& Info) const;
	FMobaCombatPlanDecision DecideNextState_Locomotion(FMobaCombatPlanPreInfo& Info) const;
	FMobaCombatPlanDecision DecideNextState_Action(FMobaCombatPlanPreInfo& Info) const;
	FMobaCombatPlanDecision DecideNextState_Dead(FMobaCombatPlanPreInfo& Info) const;

	// ~End Top State
	
	// Utils
	
	FMobaCombatPlanDecision DecideNextState_Attack(FMobaCombatPlanPreInfo& Info) const;
};
