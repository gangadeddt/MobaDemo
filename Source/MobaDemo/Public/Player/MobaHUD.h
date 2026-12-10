#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MobaHUD.generated.h"

class UMobaMainUI;
class AMobaHeroBase;

UCLASS()
class MOBADEMO_API AMobaHUD : public AHUD
{
	GENERATED_BODY()

public:
	void SetHero();
	
	UFUNCTION(BlueprintCallable, Category = "Target")
	void SetTarget(AActor* Target);
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UMobaMainUI> MainUIClass;
	
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TObjectPtr<UMobaMainUI> MainUI;
};
