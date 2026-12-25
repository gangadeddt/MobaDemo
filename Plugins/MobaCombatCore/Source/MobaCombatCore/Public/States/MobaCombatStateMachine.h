#pragma once

#include "GameplayTagContainer.h"
#include "MobaCombatState.h"
#include "Templates/UniquePtr.h"
#include "Containers/Array.h"
#include "Templates/Function.h"

class IMobaCombatPort_Targeting;
using FMobaCombatStateEvaluationCallback_Locomotion = TFunction<void (const FMobaCombatEvent_Locomotion&)>;

class MOBACOMBATCORE_API FMobaCombatStateMachine
{
public:
	FMobaCombatStateMachine();
	
	FMobaCombatStateMachine operator=(const FMobaCombatStateMachine&) = delete;
	FMobaCombatStateMachine(const FMobaCombatStateMachine&) = delete;
	
	FGameplayTag GetCurrentStateTag() const;
	void SetLocomotionPort(IMobaCombatPort_Locomotion* InPort);
	IMobaCombatPort_Locomotion* GetLocomotionPort() const { return LocomotionPort; };
	
	// 请求更换状态
	bool RequestTransition(const FMobaCombatStateTransitionRequest& Request);
	void SetEvaluationCallback(const FMobaCombatStateEvaluationCallback_Locomotion& Callback);
	void PostLocomotionEvent(const FMobaCombatEvent_Locomotion& Event);
	
	// ~Start Utils

	bool IsInLocomotion() const;
	
	// ~End Utils
	
private:
	FMobaCombatState* FindState(const FGameplayTag& TargetStateTag) const;
	void HandleLocomotionEvent(const FMobaCombatEvent_Locomotion& Event);
	
	TArray<TUniquePtr<FMobaCombatState>> States;
	FMobaCombatState* CurrentState = nullptr;
	IMobaCombatPort_Locomotion* LocomotionPort = nullptr;
	
	FMobaCombatStateEvaluationCallback_Locomotion EvaluationCallback_Locomotion;
};


