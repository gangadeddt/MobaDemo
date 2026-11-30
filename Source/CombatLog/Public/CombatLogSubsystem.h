#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CombatLogEntry.h"
#include "CombatLogSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(CombatLog, Log, All);

UCLASS()
class COMBATLOG_API UCombatLogSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	// 增加一条日志到当前记录中, 入参确保经过处理
	void PushLogToCurrent(const FCombatLogEntry& LogEntry);
	
	// 将当前记录推入历史记录, LogName 为对局名称标识
	void PushLogToHistory(const FName& LogName);
	
	// 根据 LogName 删除一条历史记录, LogName = NAME_None 则清空当前记录
	void Clear(const FName& LogName = NAME_None);
	
	// 清除所有日志
	void ClearAll();
	
	// 根据 LogName 查询日志, LogName = NAME_None 则返回当前的日志
	const TArray<FCombatLogEntry>* GetLogs(const FName& LogName = NAME_None) const;
	
private:
	// 当前的记录
	TArray<FCombatLogEntry> Current;
	
	// 记录日志与记录的对应关系
	TMap<FName, int32> HistoryMap;
	
	// 历史记录
	TArray<TArray<FCombatLogEntry>> Histories;
};
