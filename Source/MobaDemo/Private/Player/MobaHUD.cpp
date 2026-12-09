#include "MobaDemo/Public/Player/MobaHUD.h"

void AMobaHUD::BeginPlay()
{
	Super::BeginPlay();
	if (IsValid(GetOwner()))
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::MakeRandomColor(), *GetOwner()->GetName());
	}
}
