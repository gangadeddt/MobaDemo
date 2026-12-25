#pragma once

#include "GameplayTagContainer.h"

enum class EMobaCombatSubmitResult : uint8
{
	Accepted,
	Rejected,
	Ignored
};

/**
 * 命令提交结果, 供外部调用方判断状态
 */
struct FMobaCombatSubmitResult
{
	EMobaCombatSubmitResult Result = EMobaCombatSubmitResult::Rejected;
	FGameplayTag Reason;
	
	bool IsAccepted() const
	{
		return Result == EMobaCombatSubmitResult::Accepted;
	}
	
	// ~Start factory functions
	static FMobaCombatSubmitResult MakeAccepted()
	{
		FMobaCombatSubmitResult Result;
		Result.Result = EMobaCombatSubmitResult::Accepted;
		
		return Result;
	}
	
	static FMobaCombatSubmitResult MakeRejected(const FGameplayTag& Reason)
	{
		FMobaCombatSubmitResult Result;
		Result.Result = EMobaCombatSubmitResult::Rejected;
		Result.Reason = Reason;
		
		return Result;
	}
	// ~End factory functions
};

