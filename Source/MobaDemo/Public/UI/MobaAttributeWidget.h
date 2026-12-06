#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "MobaAttributeWidget.generated.h"

class UProgressBar;

UCLASS()
class MOBADEMO_API UMobaAttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void OnAttributeChanged(const FGameplayAttribute& Attribute, float NewValue, float OldValue);
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AttributeProgressBar")
	FGameplayAttribute TargetAttribute;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AttributeProgressBar")
	FGameplayAttribute MaxTargetAttribute;
	
	UPROPERTY(BlueprintReadWrite, Category = "AttributeProgressBar")
	float Value;
	
	UPROPERTY(BlueprintReadWrite, Category = "AttributeProgressBar")
	float MaxValue;
	
	UFUNCTION(BlueprintImplementableEvent)
	void PostAttributeChanged(const FGameplayAttribute& Attribute, float NewValue, float OldValue);
};
