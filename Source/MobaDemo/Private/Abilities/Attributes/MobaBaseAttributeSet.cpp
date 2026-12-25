#include "Abilities/Attributes/MobaBaseAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Net/UnrealNetwork.h"

void UMobaBaseAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Speed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, SpeedRate, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, AttackRange, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, AttackSpeed, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Attack, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Defence, COND_None, REPNOTIFY_Always);
	
}

void UMobaBaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (
		Attribute == GetSpeedAttribute() ||
		Attribute == GetAttackAttribute() ||
		Attribute == GetDefenceAttribute()
	)
	{
		if (NewValue < 0.f) NewValue = 0.f;
	}
	else if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		if (NewValue <= 0.f) NewValue = 1.f;
	}
	else if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		if (NewValue < 0.f) NewValue = 0.f;
	}
	else if (Attribute == GetAttackSpeedAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.1f, 2.5f); // 攻速限制
	}
}

void UMobaBaseAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	
	if (Attribute == GetSpeedAttribute() || Attribute == GetSpeedRateAttribute())
	{
		if (const ACharacter* Character = Cast<ACharacter>(GetOwningAbilitySystemComponent()->GetOwnerActor()))
		{
			Character->GetCharacterMovement()->MaxWalkSpeed = GetSpeed() * GetSpeedRate();
		}
	}
}

void UMobaBaseAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute() && GetHealth() <= 0.f)
	{
		const FGameplayEffectContextHandle ContextHandle = Data.EffectSpec.GetEffectContext();
		
		if (const UAbilitySystemComponent* InstigatorASC = ContextHandle.GetOriginalInstigatorAbilitySystemComponent(); IsValid(InstigatorASC))
		{
			OnOutOfHealth.Broadcast(InstigatorASC->GetAvatarActor(), GetOwningAbilitySystemComponent()->GetAvatarActor());
		}
	}
}

void UMobaBaseAttributeSet::InitAfterDefault()
{
	SetHealth(GetMaxHealth());
	SetMana(GetMaxMana());
}

void UMobaBaseAttributeSet::OnRep_Speed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Speed, OldValue);
}

void UMobaBaseAttributeSet::OnRep_SpeedRate(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, SpeedRate, OldValue);
}

void UMobaBaseAttributeSet::OnRep_AttackRange(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, AttackRange, OldValue);
}

void UMobaBaseAttributeSet::OnRep_AttackSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, AttackSpeed, OldValue);
}

void UMobaBaseAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Health, OldValue);
}

void UMobaBaseAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxHealth, OldValue);
}

void UMobaBaseAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Mana, OldValue);
}

void UMobaBaseAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, MaxMana, OldValue);
}

void UMobaBaseAttributeSet::OnRep_Attack(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Attack, OldValue);
}

void UMobaBaseAttributeSet::OnRep_Defence(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(ThisClass, Defence, OldValue);
}

/** 均已迁移至 MobaData 子系统
void UMobaBaseAttributeSet::InitAttributeSet(const UCurveTable* AttributeCurveTable, float Level)
{
	checkf(IsValid(AttributeCurveTable), TEXT("[UMobaBaseAttributeSet::InitAttributeSet] AttributeCurveTable is not valid"));
	if (!IsValid(AttributeCurveTable))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UMobaBaseAttributeSet::InitAttributeSet] AttributeCurveTable is not valid"));
		return;
	}
	
	for (const auto& Pair : AttributeCurveTable->GetRowMap())
	{
		SetPropertyByCurve(Pair.Key, Pair.Value, Level);
	}
	
	SetHealth(GetMaxHealth());
	SetMana(GetMaxMana());
}

void UMobaBaseAttributeSet::SetPropertyByCurve(const FName& PropertyName, const FRealCurve* Curve, float Level)
{
	if (!Curve)
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UMobaBaseAttributeSet::SetPropertyByCurve] 传入的曲线为空"));
		return;
	}
	
	UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent();
	if (!IsValid(ASC))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UMobaBaseAttributeSet::SetPropertyByCurve] 尚未被 ASC 占据"));
		return;
	}
	
	FProperty* Prop = GetClass()->FindPropertyByName(PropertyName);
	if (!Prop)
	{
		UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaBaseAttributeSet::SetPropertyByCurve] {0} 属性不存在", PropertyName);
		return;
	}

	if (const FGameplayAttribute Attribute(Prop); Attribute.IsValid())
	{
		ASC->SetNumericAttributeBase(Attribute, Curve->Eval(Level));
	}
	else
	{
		UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaBaseAttributeSet::SetPropertyByCurve] 设置 {0} 属性失败", PropertyName);
	}
}
*/