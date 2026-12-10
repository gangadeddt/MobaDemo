#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MobaHeroStatusWidget.generated.h"

class UMobaAttributeRegisterComponent;

UCLASS()
class MOBADEMO_API UMobaHeroStatusWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetSource(UMobaAttributeRegisterComponent* InSource);
	
private:
	TWeakObjectPtr<UMobaAttributeRegisterComponent> Source;
};
