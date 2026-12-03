#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "MobaBaseAttributeSet.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);

UCLASS()
class MOBADEMO_API UMobaBaseAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	
	void SetPropertyByCurve(const FName& PropertyName, const FRealCurve* Curve, float Level = 1.f);
	
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Speed);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, SpeedRate);
	
	UPROPERTY(BlueprintAssignable)
	FAttributesInitialized OnAttributesInitialized;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Speed)
	FGameplayAttributeData Speed; // 移动速度
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_SpeedRate)
	FGameplayAttributeData SpeedRate; // 速率
	
private:
	UPROPERTY(ReplicatedUsing = OnRep_AttributesInitialized)
	bool bAttributesInitialized {false};
	
	UFUNCTION()
	void OnRep_AttributesInitialized();
	
	UFUNCTION()
	void OnRep_Speed(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_SpeedRate(const FGameplayAttributeData& OldValue);
};
