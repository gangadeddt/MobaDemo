#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MobaBlueprintFunctionLibrary.generated.h"

class AMobaPlayerController;
class AMobaBaseCharacter;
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
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	[[deprecated]] static void MoveAndAttack(AMobaBaseCharacter* AbilityOwner, AActor* TargetActor, UPARAM(ref) FVector& Location, bool bDrawDebug = false);

	/**
	 * 
	 * @param Controller 
	 * @param Target 
	 * @return 两个单位的边缘距离, 用于计算是否在攻击范围
	 */
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static float GetEdgeDistance(AMobaPlayerController* Controller, AActor* Target);
};
