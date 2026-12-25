#include "Utils/MobaBlueprintFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaAttributeBindable.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Base/MobaBaseCharacter.h"
#include "Base/MobaHeroBase.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Widget.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerController.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"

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

void UMobaBlueprintFunctionLibrary::MoveAndAttack(AMobaBaseCharacter* AbilityOwner, AActor* TargetActor, FVector& Location,  bool bDrawDebug)
{
	if (!IsValid(AbilityOwner) || !IsValid(TargetActor)) return;
	
	const UMobaBaseAttributeSet* AttributeSet = AbilityOwner->GetAttributeSet();
	if (!IsValid(AttributeSet)) return;
	
	float TargetRadius = 0.f;
	if (const IMobaBaseInterface* MobaBaseInterface = Cast<IMobaBaseInterface>(TargetActor))
	{
		TargetRadius = MobaBaseInterface->GetRadius();
	}
	
	const float AttackRange = AttributeSet->GetAttackRange();
	
	if (bDrawDebug)
	{
		DrawDebugSphere(AbilityOwner->GetWorld(), AbilityOwner->GetActorLocation(), AttackRange, 16, FColor::Blue, false, 3.f);
	}
	
	FVector V = TargetActor->GetActorLocation() - AbilityOwner->GetActorLocation();
	V.Z = 0;
	const FVector Direction = V.GetSafeNormal();
	
	if (const float Distance = V.Size2D() - TargetRadius; Distance > AttackRange) // 只需要能接触到碰撞体积即可
	{
		UE_LOGFMT(LogMobaAbilities, Warning, "[FUnc] Dis: {0}", Distance);
		Location = AbilityOwner->GetActorLocation() + Distance * Direction;
		UE_LOG(LogMobaAbilities, Warning, TEXT("Move"));
		ActivateAbilityByTag(AbilityOwner, AbilityTags::Base::Move);
		return;
	}
	
	UE_LOG(LogMobaAbilities, Warning, TEXT("Attack"));
	ActivateAbilityByTag(AbilityOwner, AbilityTags::Base::Attack);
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

void UMobaBlueprintFunctionLibrary::BindAttributeToWidgetTree(UUserWidget* RootWidget,
	UMobaAttributeRegisterComponent* Source)
{
	if (!IsValid(RootWidget) || !IsValid(Source)) return;
	
	if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(RootWidget))
	{
		Bindable->BindAttributeSource(Source);
	}
	
	RootWidget->WidgetTree->ForEachWidgetAndDescendants([Source] (UWidget* Child)
	{
		if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(Child))
		{
			Bindable->BindAttributeSource(Source);
		}
	});
}

void UMobaBlueprintFunctionLibrary::UnbindAttributeToWidgetTree(UUserWidget* RootWidget)
{
	if (!IsValid(RootWidget)) return;
	
	RootWidget->WidgetTree->ForEachWidgetAndDescendants([] (UWidget* Child)
	{
		if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(Child))
		{
			Bindable->UnbindAttributeSource();
		}
	});
	
	if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(RootWidget))
	{
		Bindable->UnbindAttributeSource();
	}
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
