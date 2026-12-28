#include "States/MobaCombatStateMachine.h"

#include "MobaCombatCore.h"
#include "MobaCombatTags.h"
#include "States/MobaCombatDefaultStates.h"

FMobaCombatStateMachine::FMobaCombatStateMachine()
{
	States.Emplace(MakeUnique<FMobaCombatState_Idle>());
	States.Emplace(MakeUnique<FMobaCombatState_Locomotion>());
	States.Emplace(MakeUnique<FMobaCombatState_Action>());
	States.Emplace(MakeUnique<FMobaCombatState_Dead>());
	
	CurrentState = FindState(MobaCombatTags::State::Idle);
	if (CurrentState)
	{
		FMobaCombatStateTransitionRequest InitialRequest;
		InitialRequest.StateTag = MobaCombatTags::State::Idle;
		CurrentState->Enter(*this, InitialRequest);
	}
	else
	{
		UE_LOG(LogMobaCombatCore, Error, TEXT("[FMobaCombatStateMachine] 未能如期完成初始化"));
	}
}

FGameplayTag FMobaCombatStateMachine::GetCurrentStateTag() const
{
	if (!CurrentState)
	{
		return MobaCombatTags::None;
	}
	
	return CurrentState->GetStateTag();
}

void FMobaCombatStateMachine::SetLocomotionPort(IMobaCombatPort_Locomotion* InPort)
{
	if (LocomotionPort && LocomotionPort != InPort)
	{
		LocomotionPort->SetEventCallBack({});
	}
	
	LocomotionPort = InPort;
	
	if (LocomotionPort)
	{
		LocomotionPort->SetEventCallBack([this] (const FMobaCombatEvent_Locomotion& Event)
		{
			PostLocomotionEvent(Event);
		});
	}
}

bool FMobaCombatStateMachine::RequestTransition(const FMobaCombatStateTransitionRequest& Request)
{
	FMobaCombatState* NextState = FindState(Request.StateTag);
	
	if (!NextState)
	{
		return false;
	}
	
	if (NextState == CurrentState)
	{
		NextState->Enter(*this, Request);
		return true;
	}
	
	if (FMobaCombatState* PreviousState = CurrentState; PreviousState)
	{
		PreviousState->Exit(*this);
	}
	
	CurrentState = NextState;
	NextState->Enter(*this, Request);
	
	return true;
}

void FMobaCombatStateMachine::SetEvaluationCallback(const FMobaCombatStateEvaluationCallback_Locomotion& Callback)
{
	EvaluationCallback_Locomotion = Callback;
}

void FMobaCombatStateMachine::PostLocomotionEvent(const FMobaCombatEvent_Locomotion& Event)
{
	HandleLocomotionEvent(Event);
}

bool FMobaCombatStateMachine::IsInLocomotion() const
{
	return GetCurrentStateTag() == MobaCombatTags::State::Locomotion;
}

FMobaCombatState* FMobaCombatStateMachine::FindState(const FGameplayTag& TargetStateTag) const
{
	for (const auto& State : States)
	{
		if (State.IsValid() && State->GetStateTag() == TargetStateTag)
		{
			return State.Get();
		}
	}
	
	return nullptr;
}

void FMobaCombatStateMachine::HandleLocomotionEvent(const FMobaCombatEvent_Locomotion& Event)
{
	if (!CurrentState || !CurrentState->HandleLocomotionEvent(*this, Event))
	{
		return;
	}
	
	if (EvaluationCallback_Locomotion)
	{
		EvaluationCallback_Locomotion(Event);
	}
}
