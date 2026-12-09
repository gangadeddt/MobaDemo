#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MobaHUD.generated.h"

class AMobaHeroBase;

UCLASS()
class MOBADEMO_API AMobaHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> MainUIClass;
	
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TObjectPtr<UUserWidget> MainUI;
};
