#include "Planner/MobaCombatPlanner.h"

#include "MobaCombatIntent.h"
#include "Planner/MobaCombatIntentStore.h"
#include "Ports/MobaCombatLocomotionPort.h"
#include "Ports/MobaCombatTargetingPort.h"

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState(FMobaCombatPlanPreInfo& Info) const
{
	if (!CombatTagIsValid(Info.CurrentStateTag) || !Info.IntentStore)
	{
		return {};
	}
	
	if (Info.CurrentStateTag == CombatTags::State::Idle)
	{
		return DecideNextState_Idle(Info);
	}
	
	if (Info.CurrentStateTag == CombatTags::State::Locomotion)
	{
		return DecideNextState_Locomotion(Info);
	}
	
	if (Info.CurrentStateTag == CombatTags::State::Action)
	{
		return DecideNextState_Action(Info);
	}
	
	if (Info.CurrentStateTag == CombatTags::State::Dead)
	{
		return DecideNextState_Dead(Info);
	}
	
	return {};
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Idle(FMobaCombatPlanPreInfo& Info) const
{
	const FMobaCombatIntent& Intent = Info.IntentStore->GetIntent();
	
	if (Intent.Type == CombatTags::Intent::ToDeath)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Dead);
	}
	
	if (Intent.Type == CombatTags::Intent::Casting)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Action);
	}
	
	if (Intent.Type == CombatTags::Intent::MoveToLocation)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == CombatTags::Intent::AttackTarget)
	{
		return DecideNextState_Attack(Info);
	}
	
	return {};
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Locomotion(FMobaCombatPlanPreInfo& Info) const
{
	const FMobaCombatIntent& Intent = Info.IntentStore->GetIntent();
	const FMobaCombatEvent_Locomotion* LocomotionEvent = Info.LocomotionEvent;
	
	if (Intent.Type == CombatTags::Intent::ToDeath)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Dead);
	}
	
	if (Intent.Type == CombatTags::Intent::Casting)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Action);
	}
	
	if (Intent.Type == CombatTags::Intent::MoveToLocation)
	{
		if (LocomotionEvent && LocomotionEvent->IsValid())
		{
			Info.IntentStore->ClearIntent();
			return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
		}
		
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == CombatTags::Intent::AttackTarget)
	{
		if (LocomotionEvent && 
			LocomotionEvent->IsValid() &&
			LocomotionEvent->EventType != EMobaCombatEventType_Locomotion::Arrived)
		{
			return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
		}
		
		return DecideNextState_Attack(Info);
	}
		
	return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Action(FMobaCombatPlanPreInfo& Info) const
{
	const FMobaCombatIntent& Intent = Info.IntentStore->GetIntent();
	
	if (Intent.Type == CombatTags::Intent::ToDeath)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Dead);
	}
	
	if (Intent.Type == CombatTags::Intent::Casting)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Action);
	}
	
	if (Intent.Type == CombatTags::Intent::MoveToLocation)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Locomotion, Intent.Location, true);
	}
	
	if (Intent.Type == CombatTags::Intent::AttackTarget)
	{
		return DecideNextState_Attack(Info);
	}
	
	return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Dead(FMobaCombatPlanPreInfo& Info) const
{
	const FMobaCombatIntent& Intent = Info.IntentStore->GetIntent();
	
	if (Intent.Type == CombatTags::Intent::Revive)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
	}
	
	return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Dead);
}

FMobaCombatPlanDecision FMobaCombatPlanner::DecideNextState_Attack(FMobaCombatPlanPreInfo& Info) const
{
	const FMobaCombatIntent& Intent = Info.IntentStore->GetIntent();
	const IMobaCombatPort_Targeting* TargetingPort = Info.TargetingPort;
	
	if (!Intent.Target.IsValid() || !TargetingPort)
	{
		Info.IntentStore->ClearIntent();
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
	}
		
	const FMobaCombatReachResult Result = TargetingPort->QueryBasicAttackReach(Intent.Target.Get());
	if (!Result.bTargetIsValid)
	{
		Info.IntentStore->ClearIntent();
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Idle);
	}
	if (!Result.bInAttackRange)
	{
		return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Locomotion, Result.ChaseDestination, true);
	}
		
	return FMobaCombatPlanDecision::MakeDecision(CombatTags::State::Action);
}
