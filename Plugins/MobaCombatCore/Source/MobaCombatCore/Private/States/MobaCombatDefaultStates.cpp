#include "States/MobaCombatDefaultStates.h"

#include "MobaCombatTags.h"

// =================== Idle State ===================

FGameplayTag FMobaCombatState_Idle::GetStateTag() const
{
	return MobaCombatTags::State::Idle;
}

// =================== Locomotion State ===================

FGameplayTag FMobaCombatState_Locomotion::GetStateTag() const
{
	return MobaCombatTags::State::Locomotion;
}

void FMobaCombatState_Locomotion::Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request)
{
	EMobaCombatStartState_Locomotion StartState = EMobaCombatStartState_Locomotion::Rejected;
	
	if (IMobaCombatPort_Locomotion* Port = StateMachine.GetLocomotionPort())
	{
		StartState = Port->StartMove(Request.LocomotionRequest);
	}
	
	if (StartState == EMobaCombatStartState_Locomotion::Started)
	{
		return;
	}
	
	FMobaCombatEvent_Locomotion Event;
	
	if (StartState == EMobaCombatStartState_Locomotion::AlreadyAtDestination)
	{
		Event.SetType(EMobaCombatEventType_Locomotion::Arrived);
	}
	else // Rejected
	{
		Event.SetType(EMobaCombatEventType_Locomotion::Failed);
	}
	
	StateMachine.PostLocomotionEvent(Event);
}

void FMobaCombatState_Locomotion::Exit(FMobaCombatStateMachine& StateMachine)
{
	if (IMobaCombatPort_Locomotion* Port = StateMachine.GetLocomotionPort())
	{
		Port->StopMove();
	}
}

bool FMobaCombatState_Locomotion::HandleLocomotionEvent(FMobaCombatStateMachine& StateMachine, const FMobaCombatEvent_Locomotion& Event)
{
	return true;
}

// =================== Action State ===================

FGameplayTag FMobaCombatState_Action::GetStateTag() const
{
	return MobaCombatTags::State::Action;
}

void FMobaCombatState_Action::Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request)
{
	
}

void FMobaCombatState_Action::Exit(FMobaCombatStateMachine& StateMachine)
{
	
}

// =================== Dead State ===================

FGameplayTag FMobaCombatState_Dead::GetStateTag() const
{
	return MobaCombatTags::State::Dead;
}

void FMobaCombatState_Dead::Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request)
{
	if (IMobaCombatPort_Locomotion* Port = StateMachine.GetLocomotionPort())
	{
		Port->StopMove();
	}
}

void FMobaCombatState_Dead::Exit(FMobaCombatStateMachine& StateMachine)
{
	
}
