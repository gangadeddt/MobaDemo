#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MobaStartupComponent.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;
class UGameplayAbility;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaStartupComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobaStartupComponent();
	void Start();
	
private:
	bool bStart {false};
	
	UPROPERTY(EditDefaultsOnly, Category = "Startup")
	float Level {1.f};
	
	UPROPERTY(EditDefaultsOnly, Category = "Startup")
	TMap<TSubclassOf<UGameplayAbility>, bool> StartupAbilities;
	
	UPROPERTY(EditDefaultsOnly, Category = "Startup")
	TArray<TSubclassOf<UGameplayEffect>> StartupEffects;
	
	UAbilitySystemComponent* ResolveASC();
	void InitAbilities(UAbilitySystemComponent* ASC);
	void InitEffects(UAbilitySystemComponent* ASC);
};
