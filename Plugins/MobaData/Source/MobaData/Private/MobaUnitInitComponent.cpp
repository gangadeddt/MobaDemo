#include "MobaUnitInitComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "MobaData.h"
#include "MobaDataSubsystem.h"
#include "MobaDataTypes.h"
#include "MobaUnitAttributeSetInit.h"

UMobaUnitInitComponent::UMobaUnitInitComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UMobaUnitInitComponent::InitializeUnit()
{
	if (bInitialized) return true;
	
	if (!IsValid(GetOwner()))
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaUnitInitComponent::InitializeUnit] 组件未能挂载在合适的对象上"));
		return false;
	}

	if (!GetOwner()->HasAuthority())
	{
		return false;
	}
	
	UMobaDataSubsystem* MobaDataSubsystem = GetOwner()->GetGameInstance()->GetSubsystem<UMobaDataSubsystem>();
	
	if (!IsValid(MobaDataSubsystem))
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaUnitInitComponent::InitializeUnit] 子系统获取失败"));
		return false;
	}
	
	const auto& RowHandle = MobaDataSubsystem->FindUnitRowByClass(GetOwner()->GetClass());
	if (!RowHandle.IsSet())
	{
		UE_LOGFMT(LogMobaData, Error, "[UMobaUnitInitComponent::InitializeUnit] 获取 {0} 数据失败", GetOwner()->GetName());
		return false;
	}
	
	UnitRow = RowHandle.GetValue();
	const bool Res = MobaDataSubsystem->InitUnit(GetOwner(), UnitRow, InitLevel);
	
	if (!Res)
	{
		UE_LOG(LogMobaData, Error, TEXT("[UMobaUnitInitComponent::InitializeUnit] 初始化单位失败"));
		return false;
	}
	
	if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner()); IsValid(ASC))
	{
		for (UAttributeSet* Attributes : ASC->GetSpawnedAttributes())
		{
			if (IMobaUnitAttributeSetInit* Init = Cast<IMobaUnitAttributeSetInit>(Attributes))
			{
				Init->InitAfterDefault();
			}
		}
		
		if (const FMobaUnitRow* Row = UnitRow.GetRow<FMobaUnitRow>(TEXT("GrantAbilities")))
		{
			for (const FMobaAbilityEntry& Entry : Row->Abilities)
			{
				UClass* AbilityClass = Entry.AbilityClass.LoadSynchronous();
				if (!IsValid(AbilityClass))
				{
					UE_LOGFMT(LogMobaData, Warning, "[InitializeUnit] AbilityID = {0} 未配置 AbilityClass", Entry.AbilityID.ToString());
					continue;
				}
				
				const FGameplayAbilitySpecHandle Handle = ASC->GiveAbility(
					FGameplayAbilitySpec(
						AbilityClass, 
						FMath::Max(1, Entry.Level),
						INDEX_NONE, 
						GetOwner()
						));
				
				if (!Handle.IsValid())
				{
					UE_LOGFMT(LogMobaData, Error, "[InitializeUnit] GiveAbility 失败: {0}", AbilityClass->GetName());
					continue;
				}
				
				UE_LOGFMT(LogMobaData, Display, "[InitializeUnit] 授予能力 {0} (Level={1}, Auto={2})", AbilityClass->GetName(), Entry.Level, Entry.bAutoActivate);
				
				if (Entry.bAutoActivate)
				{
					ASC->TryActivateAbility(Handle);
				}
			}
		}
	}
	
	bInitialized = true;
	
	return Res;
}

TOptional<FDataTableRowHandle> UMobaUnitInitComponent::GetUnitRow() const
{
	if (!bInitialized) return {};
	
	return UnitRow;
}

int32 UMobaUnitInitComponent::GetID() const
{
	if (UnitRow.IsNull()) return INDEX_NONE;
	
	const FMobaUnitRow* Row = UnitRow.GetRow<FMobaUnitRow>(TEXT(""));
	if (!Row) return INDEX_NONE;
	
	return Row->ID;
}

FName UMobaUnitInitComponent::GetUnitName() const
{
	if (UnitRow.IsNull()) return NAME_None;
	
	const FMobaUnitRow* Row = UnitRow.GetRow<FMobaUnitRow>(TEXT(""));
	if (!Row) return NAME_None;
	
	return Row->UnitName;
}


