#include "UI/MobaMainUI.h"

#include "Base/MobaAttributeRegisterComponent.h"
#include "UI/MobaHeroStatusWidget.h"
#include "UI/MobaTargetStatusWidget.h"

void UMobaMainUI::SetHero(APawn* Hero)
{
	if (!IsValid(Hero)) return;
	
	HeroPanel->SetSource(UMobaAttributeRegisterComponent::FindForActor(Hero));
}

void UMobaMainUI::SetTarget(AActor* Target)
{
	if (!IsValid(Target)) return;
	
	TargetPanel->SetTarget(Target);
}
