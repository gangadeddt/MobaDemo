#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MobaTargetStatusWidget.generated.h"

class UMobaAttributeRegisterComponent;

UCLASS()
class MOBADEMO_API UMobaTargetStatusWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Target")
	void SetTarget(AActor* Target);
	
protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
private:
	TWeakObjectPtr<UMobaAttributeRegisterComponent> Source;
};
