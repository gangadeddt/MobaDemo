#include "Abilities/Attributes/MobaBaseAttributeSet.h"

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
}

void UMobaBaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetSpeedAttribute())
	{
		if (NewValue < 0.f) NewValue = 0.f;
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
