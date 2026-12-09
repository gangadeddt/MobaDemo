#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "MobaBaseAttributeSet.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, const FGameplayAttribute&, Attribute, float, NewValue, float, OldValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttributeSetInitialized);

UCLASS()
class MOBADEMO_API UMobaBaseAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	
	void InitAttributeSet(const UCurveTable* AttributeCurveTable, float Level = 1.f);
	void SetPropertyByCurve(const FName& PropertyName, const FRealCurve* Curve, float Level = 1.f);
	
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Speed);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, SpeedRate);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, AttackRange);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Health);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxHealth);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Mana);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxMana);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Attack);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Defence);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Speed)
	FGameplayAttributeData Speed; // 移动速度
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_SpeedRate)
	FGameplayAttributeData SpeedRate; // 速率
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_AttackRange)
	FGameplayAttributeData AttackRange; // 攻击范围
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Attack)
	FGameplayAttributeData Attack;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Defence)
	FGameplayAttributeData Defence;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChanged OnAttributeChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttributeSetInitialized OnAttributeSetInitialized;

private:
	UPROPERTY(ReplicatedUsing = OnRep_Initialized)
	bool bInitialized {false};
	
	UFUNCTION()
	void OnRep_Initialized();
	
	UFUNCTION()
	void OnRep_Speed(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_SpeedRate(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_AttackRange(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_Attack(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Defence(const FGameplayAttributeData& OldValue);
};
