#include "MobaDemo/Public/Game/MobaGameInstance.h"

#include "MobaDataSubsystem.h"
#include "MobaDataTypes.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/CurveTable.h"
#include "MobaDemo/LogDeclare.h"

namespace InitConfigPath
{
	static const FSoftObjectPath UnitTablePath(TEXT("/Game/AMoba/Config/Unit/DT_Unit.DT_Unit"));
	// 测试用 static const FSoftObjectPath AttributeTablePath(TEXT("/Game/AMoba/Config/Attributes/CT_Minion_Melee.CT_Minion_Melee"));
	static const FString AttributesPath("/Game/AMoba/Config/Attributes");
}

void UMobaGameInstance::Init()
{
	Super::Init();
	
	if (InitConfigPath::UnitTablePath.IsNull())
	{
		UE_LOG(LogMoba, Error, TEXT("[UMobaGameInstance::Init] DT_Unit 加载失败"));
		return;
	}
	
	FMobaDataConfig DataConfig;
	DataConfig.UnitTable = InitConfigPath::UnitTablePath;
	
	const FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();
	AssetRegistry.ScanPathsSynchronous({InitConfigPath::AttributesPath});
	
	FARFilter Filter;
	Filter.PackagePaths.Add(FName(*InitConfigPath::AttributesPath));
	Filter.ClassPaths.Add(UCurveTable::StaticClass()->GetClassPathName());
	Filter.bRecursivePaths = true;
	
	TArray<FAssetData> FoundAssets;
	AssetRegistry.GetAssets(Filter, FoundAssets);
	
	for (const FAssetData& AssetData : FoundAssets)
	{
		UCurveTable* CurveTable = Cast<UCurveTable>(AssetData.GetAsset());
		if (!CurveTable)
		{
			UE_LOG(LogMoba, Error, TEXT("[UMobaGameInstance::Init] 数据错误"));
			continue;
		}
		
		DataConfig.AttributeDefaultTables.Emplace(CurveTable);
	}
		
	GetSubsystem<UMobaDataSubsystem>()->Configure(DataConfig);
}
