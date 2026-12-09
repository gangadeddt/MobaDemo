#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "MobaBaseWidgetComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaBaseWidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	UMobaBaseWidgetComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
private:
	void BindAll();
	void UnbindAll();
	void Bind(UWidget* BindableWidget);
	void Unbind(UWidget* BindableWidget);
};
