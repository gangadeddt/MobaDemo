#include "UI/MobaTargetStatusWidget.h"

#include "Base/MobaAttributeBindable.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Blueprint/WidgetTree.h"

void UMobaTargetStatusWidget::SetTarget(AActor* Target)
{
	if (!IsValid(Target)) return;
	
	UMobaAttributeRegisterComponent* InSource = UMobaAttributeRegisterComponent::FindForActor(Target);
	if (!IsValid(InSource) || InSource == Source.Get()) return;
	
	Source = InSource;
	WidgetTree->ForEachWidget([InSource] (UWidget* Child)
	{
		if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(Child))
		{
			Bindable->BindAttributeSource(InSource);
		}
	});
	SetVisibility(ESlateVisibility::HitTestInvisible);
}

void UMobaTargetStatusWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (!Source.IsValid())
	{
		SetVisibility(ESlateVisibility::Collapsed);
	}
}
