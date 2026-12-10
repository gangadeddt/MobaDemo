#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MobaMainUI.generated.h"

class UMobaTargetStatusWidget;
class UMobaHeroStatusWidget;

UCLASS()
class MOBADEMO_API UMobaMainUI : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetHero(APawn* Hero);
	
	UFUNCTION(BlueprintCallable, Category = "Target")
	void SetTarget(AActor* Target);
	
protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UMobaHeroStatusWidget> HeroPanel;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UMobaTargetStatusWidget> TargetPanel;
};
