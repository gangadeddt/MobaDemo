#pragma once

#include "GameplayTagContainer.h"
#include "Ports/MobaCombatActionPort.h"
#include "Ports/MobaCombatLocomotionPort.h"

class FMobaCombatStateMachine;

struct FMobaCombatStateTransitionRequest
{
	FGameplayTag StateTag;
	FMobaCombatRequest_Locomotion LocomotionRequest;
	FMobaCombatRequest_Action ActionRequest;
};

class MOBACOMBATCORE_API FMobaCombatState
{
public:
	virtual ~FMobaCombatState() = default;
	
	// 获取当前的状态标签
	virtual FGameplayTag GetStateTag() const = 0;
	
	// 进入该状态时由状态机调用
	virtual void Enter(FMobaCombatStateMachine& StateMachine, const FMobaCombatStateTransitionRequest& Request) {}
	
	// 离开该状态时由状态机调用
	virtual void Exit(FMobaCombatStateMachine& StateMachine) {}
	
	// 处于该状态时接收到移动事件时触发
	virtual bool HandleLocomotionEvent(FMobaCombatStateMachine& StateMachine, const FMobaCombatEvent_Locomotion& Event) { return false; };
};
