#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Base/MobaAttributeBindable.h"
#include "Blueprint/UserWidget.h"
#include "MobaAttributeWidget.generated.h"

struct FOnAttributeChangeData;

UCLASS()
class MOBADEMO_API UMobaAttributeWidget : public UUserWidget, public IMobaAttributeBindable
{
	GENERATED_BODY()

public:
	virtual void BindAttributeSource(UMobaAttributeRegisterComponent* InSource) override;
	virtual void UnbindAttributeSource() override;
	
protected:
	virtual void NativeDestruct() override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void PostAttributeChange_BP(const FGameplayAttribute& Attribute, float NewValue, float OldValue);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AttributeProgressBar")
	FGameplayAttribute TargetAttribute;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AttributeProgressBar")
	FGameplayAttribute MaxTargetAttribute;
	
	UPROPERTY(BlueprintReadWrite, Category = "AttributeProgressBar")
	float Value {0.f};
	
	UPROPERTY(BlueprintReadWrite, Category = "AttributeProgressBar")
	float MaxValue {0.f};
	
private:
	void HandleAttributeChange(const FOnAttributeChangeData& Data);
	
	TWeakObjectPtr<UMobaAttributeRegisterComponent> Source;
};
