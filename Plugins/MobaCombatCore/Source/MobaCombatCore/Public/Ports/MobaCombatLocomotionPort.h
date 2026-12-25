#pragma once

#include "GameplayTagContainer.h"
#include "Math/Vector.h"
#include "Templates/Function.h"
#include "CoreTypes.h"
#include "MobaCombatTags.h"

// 移动状态
enum class EMobaCombatStartState_Locomotion : uint8
{
	Started,
	AlreadyAtDestination,
	Rejected
};

// 移动相关事件类型
enum class EMobaCombatEventType_Locomotion : uint8
{
	Arrived,
	Failed,
	Blocked
};

struct FMobaCombatRequest_Locomotion
{
	FVector Destination = FVector::ZeroVector;
	float AcceptanceRadius = 0.f; // 允许的偏差
	float WaypointRadius = 15.f; // 转角的判断容差
	bool bAllowPartialPath = true; // 是否允许走到部分可达路径的末端
};

struct FMobaCombatEvent_Locomotion
{
	EMobaCombatEventType_Locomotion EventType = EMobaCombatEventType_Locomotion::Failed;
	FGameplayTag Reason = MobaCombatTags::None;
	bool bSet = false; // 有没有设置值, 避免出现通过 EventType 恰好为 Failed 时无法判别是默认失败还是处理了之后是事件为失败的
	
	bool IsValid() const
	{
		return bSet;
	}
	
	void SetType(const EMobaCombatEventType_Locomotion& InType)
	{
		EventType = InType;
		bSet = true;
	}
	
	void Reset()
	{
		EventType = EMobaCombatEventType_Locomotion::Failed;
		Reason = MobaCombatTags::None;
		bSet = false;
	}
	
	static FMobaCombatEvent_Locomotion MakeEvent(const EMobaCombatEventType_Locomotion& InType, const FGameplayTag& InReason = MobaCombatTags::None)
	{
		FMobaCombatEvent_Locomotion Event;
		Event.EventType = InType;
		Event.Reason = InReason;
		Event.bSet = true;
		
		return Event;
	}
};

using FMobaCombatEventCallback_Locomotion = TFunction<void (const FMobaCombatEvent_Locomotion&)>;

class IMobaCombatPort_Locomotion
{
public:
	virtual ~IMobaCombatPort_Locomotion() = default;
	
	virtual EMobaCombatStartState_Locomotion StartMove(const FMobaCombatRequest_Locomotion& Request) = 0;
	
	virtual void StopMove() = 0;
	
	virtual void SetEventCallBack(FMobaCombatEventCallback_Locomotion Callback_Locomotion) = 0;
};
