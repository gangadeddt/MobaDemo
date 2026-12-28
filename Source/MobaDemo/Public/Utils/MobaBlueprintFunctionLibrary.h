#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MobaBlueprintFunctionLibrary.generated.h"

class UGameplayEffect;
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
	static float GetEdgeDistance(const AMobaBaseCharacter* StartActor, const AActor* EndActor);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static TOptional<float> CalculateBaseAttackDamage(AActor* Instigator, AActor* Target);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static float GetAttackInterval(const AActor* Target);
	
	UFUNCTION(BlueprintCallable, Category = "Utils")
	static bool IsAlive(const AActor* Target);
	
	UFUNCTION(BlueprintCallable, Category = "Utils", meta = (DisplayName = "Apply Normal Attack Damage"))
	static bool ApplyDamage_Base(AActor* Instigator, AActor* Target, const TSubclassOf<UGameplayEffect> GE, int32 Level = 1);
};
