#include "UI/MobaAttributeWidget.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaAttributeRegisterComponent.h"

void UMobaAttributeWidget::BindAttributeSource(UMobaAttributeRegisterComponent* InSource)
{
	if (Source.Get() == InSource) return;
	UnbindAttributeSource();
	
	Source = InSource;
	if (!IsValid(InSource)) return;
	
	auto OnAttributeChange = [this] (const FOnAttributeChangeData& Data)
	{
		HandleAttributeChange(Data);
	};
	
	if (TargetAttribute.IsValid())
	{
		InSource->Bind(this, TargetAttribute, OnAttributeChange);
	}
	if (MaxTargetAttribute.IsValid())
	{
		InSource->Bind(this, MaxTargetAttribute, OnAttributeChange);
	}
}

void UMobaAttributeWidget::UnbindAttributeSource()
{
	if (UMobaAttributeRegisterComponent* Register = Source.Get(); IsValid(Register))
	{
		Register->UnBindAll(this);
	}
	Source.Reset();
}

void UMobaAttributeWidget::NativeDestruct()
{
	UnbindAttributeSource();
	Super::NativeDestruct();
}

void UMobaAttributeWidget::HandleAttributeChange(const FOnAttributeChangeData& Data)
{
	if (Data.Attribute == TargetAttribute)
	{
		Value = Data.NewValue;
	}
	if (Data.Attribute == MaxTargetAttribute)
	{
		MaxValue = Data.NewValue;
	}

	PostAttributeChange_BP(Data.Attribute, Data.NewValue, Data.OldValue);
}
