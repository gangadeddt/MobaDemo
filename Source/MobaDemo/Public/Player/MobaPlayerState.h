#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySpec.h"
#include "GameFramework/PlayerState.h"
#include "MobaPlayerState.generated.h"

struct FGameplayTag;
class UGameplayAbility;
class UMobaHeroAbilitySystemComponent;
class UMobaBaseAttributeSet;

UCLASS()
class MOBADEMO_API AMobaPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AMobaPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	void Initialize(AActor* AvatarActor, const UCurveTable* AttributeCurveTable);
	void InitializeAttributes(const UCurveTable* AttributeCurveTable);
	void InitializeAbility(const TSubclassOf<UGameplayAbility>& AbilityClass, AActor* AvatarActor, const FGameplayTag& Tag);
	FGameplayAbilitySpec* GetAbilitySpecByTag(const FGameplayTag& Tag);
	void RefreshActorInfo(AActor* AvatarActor);
	
	UFUNCTION(BlueprintCallable, Category = "State|Attributes")
	UMobaBaseAttributeSet* GetAttributeSet() const;
	
	UFUNCTION(BlueprintCallable, Category = "State|Attributes")
	float GetSpeed() const; // 返回目前应该的移动速度, 用于动画蓝图
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Player")
	TObjectPtr<UMobaHeroAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UMobaBaseAttributeSet> AttributeSet;
	
	UPROPERTY()
	TMap<FGameplayTag, FGameplayAbilitySpec> AbilitySpecMapping;
	
	bool bInitialized {false};
};
