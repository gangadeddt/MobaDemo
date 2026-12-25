#include "Planner/MobaCombatPlanner.h"

#include "MobaCombatIntent.h"
#include "Planner/MobaCombatIntentStore.h"
#include "Ports/MobaCombatLocomotionPort.h"
#include "Ports/MobaCombatTargetingPort.h"

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState(
	const FGameplayTag& CurrentStateTag, 
	FMobaCombatIntentStore& IntentStore, 
	const FMobaCombatEvent_Locomotion* LocomotionEvent,
	const IMobaCombatPort_Targeting* TargetingPort
	) const
{
	if (CurrentStateTag == MobaCombatTags::State::Idle)
	{
		return DecideNextState_Idle(IntentStore, TargetingPort);
	}
	
	if (CurrentStateTag == MobaCombatTags::State::Locomotion)
	{
		return DecideNextState_Locomotion(IntentStore, LocomotionEvent, TargetingPort);
	}
	
	if (CurrentStateTag == MobaCombatTags::State::Action)
	{
		return DecideNextState_Action(IntentStore, TargetingPort);
	}
	
	return {};
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Idle(
	FMobaCombatIntentStore& IntentStore, 
	const IMobaCombatPort_Targeting* TargetingPort) const
{
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (Intent.Type == MobaCombatTags::Intent::MoveToLocation)
	{
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == MobaCombatTags::Intent::AttackTarget && TargetingPort)
	{
		return DecideNextState_Attack(IntentStore, TargetingPort);
	}
	
	return {};
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Locomotion(
	FMobaCombatIntentStore& IntentStore,
	const FMobaCombatEvent_Locomotion* LocomotionEvent,
	const IMobaCombatPort_Targeting* TargetingPort) const
{
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (Intent.Type == MobaCombatTags::Intent::MoveToLocation)
	{
		if (LocomotionEvent && LocomotionEvent->IsValid())
		{
			IntentStore.ClearIntent();
			return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
		}
		
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == MobaCombatTags::Intent::AttackTarget)
	{
		if (LocomotionEvent && 
			LocomotionEvent->IsValid() &&
			LocomotionEvent->EventType != EMobaCombatEventType_Locomotion::Arrived)
		{
			return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
		}
		
		return DecideNextState_Attack(IntentStore, TargetingPort);
	}
		
	return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Attack(
	FMobaCombatIntentStore& IntentStore,
	const IMobaCombatPort_Targeting* TargetingPort) const
{
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (!Intent.Target.IsValid() || !TargetingPort)
	{
		IntentStore.ClearIntent();
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
	}
		
	const FMobaCombatReachResult Result = TargetingPort->QueryBasicAttackReach(Intent.Target.Get());
	if (!Result.bTargetIsValid)
	{
		IntentStore.ClearIntent();
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
	}
	if (!Result.bInAttackRange)
	{
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Locomotion, Result.ChaseDestination, true);
	}
		
	return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Action);
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Action(
	FMobaCombatIntentStore& IntentStore,
	const IMobaCombatPort_Targeting* TargetingPort) const
{
	const FMobaCombatIntent& Intent = IntentStore.GetIntent();
	
	if (Intent.Type == MobaCombatTags::Intent::MoveToLocation)
	{
		return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == MobaCombatTags::Intent::AttackTarget)
	{
		return DecideNextState_Attack(IntentStore, TargetingPort);
	}
	
	return FMobaCombatPlanDecision::MakeDecision(MobaCombatTags::State::Idle);
}
