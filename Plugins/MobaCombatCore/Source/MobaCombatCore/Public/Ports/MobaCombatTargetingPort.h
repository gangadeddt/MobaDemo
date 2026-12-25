#pragma once

#include "Math/Vector.h"

// 检测结果
struct FMobaCombatReachResult
{
	bool bTargetIsValid = false; // 目标是否有效, 是否死亡等
	bool bInAttackRange = false; // 目标是否在攻击范围
	FVector ChaseDestination = FVector::ZeroVector; // 目标不在攻击范围内的时候要设置的追击目的地
};

class IMobaCombatPort_Targeting
{
public:
	virtual ~IMobaCombatPort_Targeting() = default;

	// 查询目标是否处于攻击范围并设置返回数据
	virtual FMobaCombatReachResult QueryBasicAttackReach(AActor* Target) const = 0;
	
	// 抵达后进行攻击
	virtual void AttackWhenReached(AActor* Target) const = 0;
};