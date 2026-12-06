#include "UI/MobaAttributeWidget.h"

#include "Components/ProgressBar.h"

void UMobaAttributeWidget::OnAttributeChanged(const FGameplayAttribute& Attribute, float NewValue, float OldValue)
{
	if (Attribute == TargetAttribute)
	{
		Value = NewValue;
	}
	else if (Attribute == MaxTargetAttribute)
	{
		MaxValue = NewValue;
	}
	else
	{
		return;
	}
	
	PostAttributeChanged(Attribute, NewValue, OldValue);
}


