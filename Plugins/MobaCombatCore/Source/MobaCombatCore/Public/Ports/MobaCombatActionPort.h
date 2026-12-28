#pragma once

#include "GameplayTagContainer.h"
#include "UObject/WeakObjectPtr.h"
#include "CoreTypes.h"
#include "MobaCombatActionPort.generated.h"

class IMobaCombatPort_Action;

enum class EMobaCombatStartActionResult_Action
{
	Accepted,
	Blocked,
	Rejected
};

enum class EMobaCombatActionState
{
	None,
	Begin, // 开始
	Startup, // 前摇等前置阶段
	Triggered, // 行为确定触发
	Recovery, // 后摇等后置阶段
	End // 结束
};

struct FMobaCombatRequest_Action
{
	FGameplayTag ActionType;
	TWeakObjectPtr<AActor> Instigator; // 行为发起者
	TWeakObjectPtr<AActor> Target;
};

struct FMobaCombatEvent_Action
{
	FGameplayTag ActionType;
	EMobaCombatActionState ActionState;
	TWeakObjectPtr<AActor> Target;
};

using FMobaCombatEventCallback_Action = TFunction<void (const FMobaCombatEvent_Action&)>;

UINTERFACE()
class UMobaCombatPort_Action : public UInterface
{
	GENERATED_BODY()	
};

/**
 * 行为接口
 * UMobaCombatComponent 将会根据该接口以及其相关的生命周期对行为进行管理和预测
 */
class MOBACOMBATCORE_API IMobaCombatPort_Action
{
	GENERATED_BODY()
	
public:
	virtual EMobaCombatActionState GetCurrentState() const = 0;
	virtual FGameplayTag GetActionType() const = 0;
	virtual EMobaCombatStartActionResult_Action StartAction(const FMobaCombatRequest_Action& Request) = 0;
	virtual void CancelAction() = 0;
	virtual void SetEventCallback(const FMobaCombatEventCallback_Action& Callback) = 0;
};
