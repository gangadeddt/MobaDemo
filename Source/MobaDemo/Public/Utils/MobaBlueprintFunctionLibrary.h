#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MobaBlueprintFunctionLibrary.generated.h"

class UMobaAttributeRegisterComponent;
class UWidget;
struct FOnAttributeChangeData;
struct FGameplayAttribute;
class UAbilitySystemComponent;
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
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static float GetEdgeDistance(const AMobaBaseCharacter* StartActor, const AActor* EndActor);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static TOptional<float> CalculateBaseAttackDamage(AActor* Instigator, AActor* Target);
	
	[[deprecated]] static void BindAttributeToWidgetTree(UUserWidget* RootWidget, UMobaAttributeRegisterComponent* Source);
	[[deprecated]] static void UnbindAttributeToWidgetTree(UUserWidget* RootWidget);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static float GetAttackInterval(const AActor* Target);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static bool IsAlive(const AActor* Target);
};
