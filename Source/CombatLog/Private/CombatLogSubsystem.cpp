#include "CombatLogSubsystem.h"

#include "GameFramework/Actor.h"

DEFINE_LOG_CATEGORY(CombatLog);

void UCombatLogSubsystem::PushLogToCurrent(const FCombatLogEntry& LogEntry)
{
	Current.Emplace(LogEntry);
}

void UCombatLogSubsystem::PushLogToHistory(const FName& LogName)
{
	checkf(!LogName.IsNone(), TEXT("[UCombatLogSubsystem] PushLogToHistory(const FName& LogName) => LogName 为对局标识, 不可为空"));
	
	if (LogName.IsNone())
	{
		UE_LOG(CombatLog, Warning, TEXT("[UCombatLogSubsystem] PushLogToHistory(const FName& LogName) => LogName Is None"));
		return;
	}
	
	if (Current.IsEmpty())
	{
		UE_LOGFMT(CombatLog, Warning, "[UCombatLogSubsystem] PushLogToHistory(const FName& LogName) => {0} 记录为空", LogName);
		return;
	}
	
	if (HistoryMap.Find(LogName))
	{
		UE_LOGFMT(CombatLog, Warning, "[UCombatLogSubsystem] PushLogToHistory(const FName& LogName) => {0} 记录已存在", LogName);
		return;
	}
	
	Histories.Push(MoveTemp(Current));
	Clear(); // 当前的日志已迁移, 删除当前日志
	HistoryMap.Emplace(LogName, Histories.Num() - 1);
}

void UCombatLogSubsystem::Clear(const FName& LogName)
{
	if (LogName.IsNone())
	{
		Current.Empty();
		return;
	}
	
	const int32* Index = HistoryMap.Find(LogName);
	if (!Index) return;
	
	const int32 RemovedIndex = *Index;
	Histories.RemoveAt(RemovedIndex);
	HistoryMap.FindAndRemoveChecked(LogName);
	for (auto& Pair : HistoryMap)
	{
		if (Pair.Value > RemovedIndex)
		{
			--Pair.Value;
		}
	}
}

void UCombatLogSubsystem::ClearAll()
{
	Current.Empty();
	Histories.Empty();
	HistoryMap.Empty();
}

const TArray<FCombatLogEntry>* UCombatLogSubsystem::GetLogs(const FName& LogName) const
{
	
	if (LogName.IsNone()) return &Current;
	
	const int32* Index = HistoryMap.Find(LogName);
	if (!Index) return nullptr;
	return &Histories[*Index];
}
