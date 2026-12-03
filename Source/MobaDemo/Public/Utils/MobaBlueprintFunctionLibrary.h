#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MobaBlueprintFunctionLibrary.generated.h"

struct FGameplayTag;

UCLASS()
class MOBADEMO_API UMobaBlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static void RotateActorFaceToTarget(AActor* SourceActor, const FVector& TargetLocation);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static void ActivateAbilityByTag(AActor* Owner, const FGameplayTag& Tag);
};
