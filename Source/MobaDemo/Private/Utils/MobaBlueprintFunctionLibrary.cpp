#include "Utils/MobaBlueprintFunctionLibrary.h"

#include "AbilitySystemComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MobaDemo/LogDeclare.h"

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
