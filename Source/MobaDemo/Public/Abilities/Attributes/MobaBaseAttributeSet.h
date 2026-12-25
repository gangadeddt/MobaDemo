#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "MobaUnitAttributeSetInit.h"
#include "MobaBaseAttributeSet.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOutOfHealth, AActor*, Instigator, AActor*, Target);

UCLASS()
class MOBADEMO_API UMobaBaseAttributeSet : public UAttributeSet, public IMobaUnitAttributeSetInit
{
	GENERATED_BODY()
	
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	virtual void InitAfterDefault() override;
	
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Speed);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, SpeedRate);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, AttackRange);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, AttackSpeed);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Health);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxHealth);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Mana);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxMana);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Attack);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Defence);
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Speed)
	FGameplayAttributeData Speed;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_SpeedRate)
	FGameplayAttributeData SpeedRate;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_AttackRange)
	FGameplayAttributeData AttackRange;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_AttackSpeed)
	FGameplayAttributeData AttackSpeed;
	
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
	FOnOutOfHealth OnOutOfHealth;

private:
	UFUNCTION()
	void OnRep_Speed(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_SpeedRate(const FGameplayAttributeData& OldValue);
	
	UFUNCTION()
	void OnRep_AttackRange(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_AttackSpeed(const FGameplayAttributeData& OldValue);
	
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
