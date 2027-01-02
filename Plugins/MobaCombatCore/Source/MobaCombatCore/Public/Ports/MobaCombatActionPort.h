#pragma once

#include "GameplayTagContainer.h"
#include "UObject/WeakObjectPtr.h"
#include "CoreTypes.h"
#include "MobaCombatActionPort.generated.h"

class IMobaCombatPort_Action;

enum class EMobaCombatStartActionResult
{
	Accepted,
	Blocked,
	Rejected
};

enum class EMobaCombatActionPhase
{
	None,
	Begin, // 开始
	Startup, // 前摇等前置阶段
	Triggered, // 行为确定触发
	Recovery, // 后摇等后置阶段
	End // 结束
};

USTRUCT()
struct FMobaCombatActionContext
{
	GENERATED_BODY()
	
	UPROPERTY()
	FGameplayTag ActionType;
	
	UPROPERTY()
	TWeakObjectPtr<AActor> Instigator;
	
	UPROPERTY()
	TWeakObjectPtr<AActor> Target;
	
	UPROPERTY()
	FVector Location = FVector::ZeroVector;
	
	UPROPERTY()
	FVector Direction = FVector::ZeroVector;
	
	UPROPERTY()
	bool bNeedTriggerLocally = false;
	
	UPROPERTY()
	int32 Sequence = INDEX_NONE;
};

struct FMobaCombatActionInfo
{
	FGameplayTag ActionType;
	TWeakObjectPtr<AActor> OwnerActor = nullptr;
	bool bNeedTriggerLocally = false;
};

struct FMobaCombatEvent_Action
{
	FGameplayTag ActionType;
	EMobaCombatActionPhase ActionState;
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
	virtual EMobaCombatActionPhase GetCurrentState() const = 0;
	virtual FGameplayTag GetActionType() const = 0;
	virtual FMobaCombatActionInfo GetActionInfo() const = 0;
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) = 0;
	virtual void CancelAction() = 0;
	virtual void SetEventCallback(const FMobaCombatEventCallback_Action& Callback) = 0;
};
