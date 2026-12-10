#include "MobaDemo/Public/Player/MobaHUD.h"

#include "Base/MobaHeroBase.h"
#include "UI/MobaMainUI.h"

void AMobaHUD::SetHero()
{
	const APlayerController* PC = GetOwningPlayerController();
	if (!IsValid(PC) || !IsValid(MainUI)) return;
	
	MainUI->SetHero(PC->GetPawn());
}

void AMobaHUD::SetTarget(AActor* Target)
{
	if (!IsValid(Target) || !IsValid(MainUI)) return;
	
	MainUI->SetTarget(Target);
}

void AMobaHUD::BeginPlay()
{
	Super::BeginPlay();
	
	if (MainUIClass)
	{
		MainUI = CreateWidget<UMobaMainUI>(GetOwningPlayerController(), MainUIClass);
		if (IsValid(MainUI))
		{
			MainUI->AddToViewport();
			SetHero();
		}
	}
}
