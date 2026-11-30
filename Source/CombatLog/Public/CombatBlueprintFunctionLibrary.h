#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "CombatBlueprintFunctionLibrary.generated.h"

enum class ECombatLogType : uint8;
struct FCombatLogEntry;

UCLASS()
class COMBATLOG_API UCombatBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	// 类型转 FString
	UFUNCTION(BlueprintCallable, Category = "CombatLog")
	static FString CombatLogTypeToString(const ECombatLogType& Type);

	/**
	 * 格式化日志内容
	 * @param CombatLogEntry 要转换的日志结构体
	 * @param Instigator 发起者
	 * @param Target 目标
	 * @param Payload 载荷
	 * @param bKeep 是否保持输入的数据, 为 true 时, 只会在 CombatLogEntry.Message 前添加时间戳和标签
	 */
	UFUNCTION(BlueprintCallable, Category = "CombatLog")
	static void TransCombatLog(UPARAM(ref) FCombatLogEntry& CombatLogEntry, const AActor* Instigator = nullptr, 
		const AActor* Target = nullptr, const float Payload = 0.f, const bool bKeep = false);
	
	// 中立单位造成击杀
	UFUNCTION(BlueprintCallable, Category = "CombatLog", meta = (DisplayName = "Trans Netral Kill"))
	static void TransCombatLog_NeutralKill(UPARAM(ref) FCombatLogEntry& CombatLogEntry, const AActor* Instigator, const AActor* Target);
};
