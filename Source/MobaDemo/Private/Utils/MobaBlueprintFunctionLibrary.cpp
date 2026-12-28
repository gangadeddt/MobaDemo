#include "Utils/MobaBlueprintFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaAttributeBindable.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Base/MobaBaseCharacter.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "MobaDemo/LogDeclare.h"
#include "Tags/SetByCallerTags.h"

void UMobaBlueprintFunctionLibrary::RotateActorFaceToTarget(AActor* SourceActor, const FVector& TargetLocation)
{
	if (!IsValid(SourceActor)) return;
	const FVector Location {SourceActor->GetActorLocation().X, SourceActor->GetActorLocation().Y, 0.f};
	const FVector Dir = TargetLocation - Location;
	SourceActor->SetActorRelativeRotation(Dir.Rotation());
}

void UMobaBlueprintFunctionLibrary::ActivateAbilityByTag(AActor* Owner, const FGameplayTag& Tag)
{
	UAbilitySystemComponent* AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Owner);
	if (!IsValid(AbilitySystemComponent))
	{
		UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaBlueprintFunctionLibrary::ActivateAbilityByTag] {0} 上没有找到 AbilitySystemComponent", Owner->GetName());
		return;
	}
	AbilitySystemComponent->TryActivateAbilitiesByTag(Tag.GetSingleTagContainer());
}

float UMobaBlueprintFunctionLibrary::GetEdgeDistance(const AMobaBaseCharacter* StartActor, const AActor* EndActor)
{
	if (!IsValid(StartActor) || !IsValid(EndActor)) return 0.f;
	
	const FVector Start = StartActor->GetActorLocation();
	const FVector End = EndActor->GetActorLocation();
	const float AttackRange = StartActor->GetAttackRange();
	float TargetRadius = 0.f;
	
	if (const IMobaBaseInterface* BaseInterface = Cast<IMobaBaseInterface>(EndActor))
	{
		TargetRadius = BaseInterface->GetRadius();
	}
	
	const float Distance = FVector::Dist2D(Start, End);
	const float EdgeDistance = Distance - AttackRange - TargetRadius;
	return EdgeDistance;
}

TOptional<float> UMobaBlueprintFunctionLibrary::CalculateBaseAttackDamage(AActor* Instigator, AActor* Target)
{
	if (!IsValid(Instigator) || !IsValid(Target)) return {};
	
	const IMobaBaseInterface* InstigatorInterface = Cast<IMobaBaseInterface>(Instigator);
	const IMobaBaseInterface* TargetInterface = Cast<IMobaBaseInterface>(Target);
	if (!InstigatorInterface || !TargetInterface) return {};
	
	const UMobaBaseAttributeSet* InstigatorAttributes = InstigatorInterface->GetAttributeSet();
	const UMobaBaseAttributeSet* TargetAttributes = TargetInterface->GetAttributeSet();
	if (!InstigatorAttributes || !TargetAttributes) return {};
	
	const float InstigatorAttack = InstigatorAttributes->GetAttack();
	const float TargetDefence = TargetAttributes->GetDefence();
	
	return FMath::Clamp(InstigatorAttack - TargetDefence, 0.f, InstigatorAttack);
}

float UMobaBlueprintFunctionLibrary::GetAttackInterval(const AActor* Target)
{
	if (const IMobaBaseInterface* BaseInterface = Cast<IMobaBaseInterface>(Target))
	{
		const float AttackSpeed = BaseInterface->GetAttackSpeed();
		
		if (AttackSpeed <= 0.f)
		{
			UE_LOGFMT(
				LogMoba,
				Error,
				"[UMobaBlueprintFunctionLibrary::GetAttackInterval] {0} 的攻击速度设置错误, AttackSpeed: {1}, 已回退至 1.0",
				Target->GetName(),
				AttackSpeed
			);
			return 1.f;
		}
		
		return 1.f / FMath::Clamp(AttackSpeed, 0.1f, 2.5f);
	}
	
	return 1.f;
}

bool UMobaBlueprintFunctionLibrary::IsAlive(const AActor* Target)
{
	if (const IMobaBaseInterface* TargetInterface = Cast<IMobaBaseInterface>(Target))
	{
		return TargetInterface->IsAlive();
	}
	
	return false;
}

bool UMobaBlueprintFunctionLibrary::ApplyDamage_Base(
	AActor* Instigator, 
	AActor* Target,
	const TSubclassOf<UGameplayEffect> GE,
	int32 Level)
{
	if (!IsValid(Instigator) || !IsValid(Target) || !GE)
	{
		return false;
	}
	
	const IMobaBaseInterface* TargetInterface = Cast<IMobaBaseInterface>(Target);
	if (!TargetInterface || !TargetInterface->IsAlive())
	{
		return false;
	}
	
	const UAbilitySystemComponent* InstigatorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Instigator);
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
	if (!IsValid(InstigatorASC) || !IsValid(TargetASC))
	{
		return false;
	}
	
	const FGameplayEffectSpecHandle SpecHandle = InstigatorASC->MakeOutgoingSpec(GE, Level, InstigatorASC->MakeEffectContext());
	if (!SpecHandle.IsValid())
	{
		return false;
	}
	
	TOptional<float> Damage = CalculateBaseAttackDamage(Instigator, Target);
	if (!Damage.IsSet())
	{
		return false;
	}
	
	SpecHandle.Data->SetSetByCallerMagnitude(SetByCallerTags::ApplyDamage, -Damage.GetValue());
	TargetASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	
	return true;
}
