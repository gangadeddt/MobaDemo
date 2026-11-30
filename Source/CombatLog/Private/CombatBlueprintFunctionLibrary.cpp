#include "CombatBlueprintFunctionLibrary.h"

#include "CombatLogEntry.h"

FString UCombatBlueprintFunctionLibrary::CombatLogTypeToString(const ECombatLogType& Type)
{
	switch (Type)
	{
	case ECombatLogType::Log:
		return TEXT("Log");
	case ECombatLogType::Dialog:
		return TEXT("Dialog");
	case ECombatLogType::Kill:
		return TEXT("Kill");
	case ECombatLogType::None:
	default:
		return TEXT("None");
	}
}

void  UCombatBlueprintFunctionLibrary::TransCombatLog(FCombatLogEntry& CombatLogEntry, const AActor* Instigator, 
	const AActor* Target, const float Payload, const bool bKeep)
{
	const FString TypeName = CombatLogTypeToString(CombatLogEntry.Type);
	FString LogMessage = FString::Printf(TEXT("%.2f: [%s] "), CombatLogEntry.TimeStamp, *TypeName);
	
	// 保留外部内容
	if (bKeep)
	{
		CombatLogEntry.Message = LogMessage + CombatLogEntry.Message;
		return;
	}
	
	switch (CombatLogEntry.Type)
	{
	case ECombatLogType::Log:
		LogMessage += CombatLogEntry.Message;
		break;
	case ECombatLogType::Dialog:
		{
			checkf(IsValid(Instigator), TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog] Dialog Instigator is not valid"));
			
			if (!IsValid(Instigator)) return;
			
			FString AppendMsg = FString::Printf(TEXT("%s: %s"), *Instigator->GetName(), *CombatLogEntry.Message);
			LogMessage += AppendMsg;
			break;
		}
	case ECombatLogType::Kill:
		{
			checkf(IsValid(Instigator), TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog] Kill Instigator is not valid"));
			checkf(IsValid(Target), TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog] Kill Target is not valid"));
			
			if (!IsValid(Instigator) || !IsValid(Target)) return;
			
			if (Instigator != Target) // 他杀
			{
				FString AppendMsg = FString::Printf(TEXT("%s 击杀了 %s, 获得了 %d 金币"), *Instigator->GetName(), *Target->GetName(), FMath::FloorToInt(Payload));
				LogMessage += AppendMsg;
			}
			else // 自杀
			{
				FString AppendMsg = FString::Printf(TEXT("%s 自杀了"), *Instigator->GetName());
				LogMessage += AppendMsg;
			}
			break;
		}
	case ECombatLogType::None:
	default:
		break;
	}
	
	CombatLogEntry.Message = LogMessage;
}

void UCombatBlueprintFunctionLibrary::TransCombatLog_NeutralKill(FCombatLogEntry& CombatLogEntry,
	const AActor* Instigator, const AActor* Target)
{
	checkf(CombatLogEntry.Type != ECombatLogType::Kill, TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog_NeutralKill] CombatLogEntry.Type != ECombatLogType::Kill"));
	checkf(IsValid(Instigator), TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog_NeutralKill] Kill Instigator is not valid"));
	checkf(IsValid(Target), TEXT("[UCombatBlueprintFunctionLibrary::TransCombatLog_NeutralKill] Kill Target is not valid"));
			
	if (!IsValid(Instigator) || !IsValid(Target)) return;
	
	if (CombatLogEntry.Type != ECombatLogType::Kill)
	{
		return;
	}
	CombatLogEntry.Message = FString::Printf(TEXT("%s 击杀了 %s"), *Instigator->GetName(), *Target->GetName());
	TransCombatLog(CombatLogEntry, Instigator, Target, 0.f, true);
}
