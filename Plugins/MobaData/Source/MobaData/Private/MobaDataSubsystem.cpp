#include "MobaDataSubsystem.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "MobaData.h"
#include "MobaDataTypes.h"

void UMobaDataSubsystem::Configure(const FMobaDataConfig& InConfig)
{
	if (bConfigured) return;
	
	UnitTable = Cast<UDataTable>(InConfig.UnitTable.LoadSynchronous());
	
	if (!IsValid(UnitTable))
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::Configure] 输入的路径不合法"));
		return;
	}
	
	for (const auto& SoftTable : InConfig.AttributeDefaultTables)
	{
		if (UCurveTable* Table = SoftTable.LoadSynchronous())
		{
			AttributeTables.Add(Table);
		}
	}
	
#if WITH_EDITOR
	FString TableNames;
	int32 Count = 0;
	for (const UCurveTable* Table : AttributeTables)
	{
		++Count;
		TableNames += GetNameSafe(Table);
		if (Count % 3 == 0)
		{
			TableNames += TEXT("\n");
		}
		else
		{
			TableNames += TEXT("\t");
		}
	}
	UE_LOGFMT(LogMobaData, Display, "[UMobaDataSubsystem::Configure] \nUnitTable = {0}, Num = {1} \n ==== 属性表名称 ==== \n{2}",
		GetNameSafe(UnitTable), AttributeTables.Num(), TableNames);
#endif
	
	for (UCurveTable* Table : AttributeTables)
	{
		RegisteredPaths.Emplace(Table);
		
		// for (auto& Row : Table->GetRowMap())
		// {
		// 	UE_LOGFMT(LogMobaData, Warning, "[UMobaDataSubsystem::Configure] Name: {0}, Val: {1}", Row.Key, Row.Value->Eval(1.f));
		// }
	}
	
	if (!ValidateData())
	{
		UE_LOG(LogMobaData, Warning, TEXT("[UMobaDataSubsystem::Configure] 校验失败"));
		RegisteredPaths.Empty();
		return;
	}
	
	if (!RegisteredPaths.IsEmpty())
	{
		UAbilitySystemGlobals::Get().AddAttributeDefaultTables(FName("MobaData"), RegisteredPaths);
	}
	
	bConfigured = true;
}

bool UMobaDataSubsystem::InitUnit(AActor* UnitActor, const FDataTableRowHandle& UnitRow, int32 Level)
{
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(UnitActor);
	if (!IsValid(ASC) || !ASC->IsOwnerActorAuthoritative()) return false;
	
	const FMobaUnitRow* Row = UnitRow.GetRow<FMobaUnitRow>(TEXT("InitRow"));
	if (!Row || Row->UnitName.IsNone()) return false;
	
	return InitAttributes(ASC, Row->UnitName, Level);
}

TOptional<FDataTableRowHandle> UMobaDataSubsystem::FindUnitRowByID(int32 ID) const
{
	if (!bConfigured) return {};
	
	TArray<FMobaUnitRow*> Rows;
	UnitTable->GetAllRows<FMobaUnitRow>(TEXT(""), Rows);
	
	for (const auto& Row : Rows)
	{
		if (Row->ID == ID)
		{
			FDataTableRowHandle RowHandle;
			RowHandle.DataTable = UnitTable;
			RowHandle.RowName = Row->UnitName;
			return RowHandle;
		}
	}
	
	return {};
}

TOptional<FDataTableRowHandle> UMobaDataSubsystem::FindUnitRowByName(FName UnitName) const
{
	if (!bConfigured) return {};
	
	TArray<FMobaUnitRow*> Rows;
	UnitTable->GetAllRows<FMobaUnitRow>(TEXT(""), Rows);
	
	for (const auto& Row : Rows)
	{
		if (Row->UnitName == UnitName)
		{
			FDataTableRowHandle RowHandle;
			RowHandle.DataTable = UnitTable;
			RowHandle.RowName = Row->UnitName;
			return RowHandle;
		}
	}
	
	return {};
}

TOptional<FDataTableRowHandle> UMobaDataSubsystem::FindUnitRowByClass(const UClass* UnitClass) const
{
	if (!bConfigured) return {};
	
	TArray<FMobaUnitRow*> Rows;
	UnitTable->GetAllRows<FMobaUnitRow>(TEXT(""), Rows);
	
	for (const auto& Row : Rows)
	{
		if (Row->UnitClass == UnitClass)
		{
			FDataTableRowHandle RowHandle;
			RowHandle.DataTable = UnitTable;
			RowHandle.RowName = Row->UnitName;
			return RowHandle;
		}
	}
	
	return {};
}

bool UMobaDataSubsystem::InitAttributes(UAbilitySystemComponent* ASC, FName GroupName, int32 Level)
{
	if (ASC->GetSpawnedAttributes().IsEmpty())
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::InitAttributes] 属性集为空"));
		return false;
	}
	
	const FAttributeSetInitter* Initter = UAbilitySystemGlobals::Get().GetAttributeSetInitter();
	if (!Initter)
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::InitAttributes] Initter 为空"));
		return false;
	}
	
	Initter->InitAttributeSetDefaults(ASC, GroupName, Level, true);
	
	return true;
}

bool UMobaDataSubsystem::ValidateData() const
{
	if (!IsValid(UnitTable))
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] 表格未配置"));
		return false;
	}
	
	if (AttributeTables.IsEmpty()) // TODO 做属性表的正确性检测以及判断是否要和 UnitTable 分开校验
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] 属性表为空"));
		return false;
	}
	
	TArray<FMobaUnitRow*> UnitRows;
	UnitTable->GetAllRows<FMobaUnitRow>(TEXT("UnitRows"), UnitRows);
	TSet<FName> UnitNameSet;
	TSet<FMobaUnitRow::Type_ID> UnitIDSet;
	TSet<TSoftClassPtr<AActor>> UnitClassSet;
	
	for (const FMobaUnitRow* Row : UnitRows)
	{
		if (Row->ID <= 0)
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} is not valid", Row->ID);
			return false;
		}
		
		if (UnitIDSet.Contains(Row->ID))
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} is repeated", Row->ID);
			return false;
		}
		
		if (Row->UnitName.IsNone())
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} 的 UnitName is None", Row->ID);
			return false;
		}
		
		if (UnitNameSet.Contains(Row->UnitName))
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} 的 UnitName => {1} is repeated", Row->ID, Row->UnitName);
			return false;
		}
		
		if (Row->UnitClass.IsNull())
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} 's UnitClass is null", Row->ID);
			return false;
		}

		if (UnitClassSet.Contains(Row->UnitClass))
		{
			UE_LOGFMT(LogMobaData, Error, "[UMobaDataSubsystem::ValidateData] ID {0} 's UnitClass is repeated", Row->ID);
			return false;
		}
		
		UnitNameSet.Add(Row->UnitName);
		UnitIDSet.Add(Row->ID);
		UnitClassSet.Add(Row->UnitClass);
	}
	
	// const TArray<FName> RowNames = UnitTable->GetRowNames();
	// if (UnitNameSet.Num() != RowNames.Num())
	// {
	// 	UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] 存在不匹配的行"));
	// 	return false;
	// }
	//
	// for (FName RowName : RowNames)
	// {
	// 	if (!UnitNameSet.Contains(RowName))
	// 	{
	// 		UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] 存在重复的行"));
	// 		return false;
	// 	}
	// }
	
	for (const auto& Pair : UnitTable->GetRowMap())
	{
		if (!UnitTable || UnitTable->GetRowStruct() != FMobaUnitRow::StaticStruct())
		{
			UE_LOG(LogMobaData, Error, TEXT("UnitTable 的 RowStruct 不是 FMobaUnitRow"));
			return false;
		}
		
		const FMobaUnitRow* Row = reinterpret_cast<const FMobaUnitRow*>(Pair.Value);
		if (!Row)
		{
			UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] 转换失败, 类型不匹配"));
			return false;
		}
		
		if (Row->UnitName != Pair.Key)
		{
			UE_LOG(LogMobaData, Error, TEXT("[UMobaDataSubsystem::ValidateData] RowName 需要与 UnitName 保持一致"));
			return false;
		}
	}
	
	return true;
}

TOptional<FDataTableRowHandle> UMobaDataSubsystem::FindUnitRowImpl(int32 ID, FName UnitName,
	const UClass* UnitClass) const
{
	TArray<FMobaUnitRow*> Rows;
	UnitTable->GetAllRows<FMobaUnitRow>(TEXT(""), Rows);
	
	for (const auto& Row : Rows)
	{
		if (Row->ID == ID || Row->UnitName == UnitName || Row->UnitClass == UnitClass)
		{
			FDataTableRowHandle RowHandle;
			RowHandle.DataTable = UnitTable;
			RowHandle.RowName = Row->UnitName;
			return RowHandle;
		}
	}
	
	return {};
}
