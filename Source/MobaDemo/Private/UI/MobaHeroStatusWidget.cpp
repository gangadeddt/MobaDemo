#include "UI/MobaHeroStatusWidget.h"

#include "Base/MobaAttributeBindable.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Blueprint/WidgetTree.h"

void UMobaHeroStatusWidget::SetSource(UMobaAttributeRegisterComponent* InSource)
{
	if (!IsValid(InSource) || InSource == Source.Get() || Source.IsValid()) return;
	
	Source = InSource;
	WidgetTree->ForEachWidget([InSource] (UWidget* Child)
	{
		if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(Child))
		{
			Bindable->BindAttributeSource(InSource);
		}
	});
}
