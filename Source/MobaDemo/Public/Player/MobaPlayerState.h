#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "MobaPlayerState.generated.h"

class UMobaHeroAbilitySystemComponent;
class UMobaBaseAttributeSet;

UCLASS()
class MOBADEMO_API AMobaPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AMobaPlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	void Initialize(AActor* AvatarActor, const UCurveTable* AttributeCurveTable);
	void InitializeAttributes(const UCurveTable* AttributeCurveTable);
	
	UFUNCTION(BlueprintCallable, Category = "State|Attributes")
	UMobaBaseAttributeSet* GetAttributeSet() const;
	
	UFUNCTION(BlueprintCallable, Category = "State|Attributes")
	float GetSpeed() const; // 返回目前应该的移动速度, 用于动画蓝图
	
	UPROPERTY(BlueprintReadWrite, Category = "State|Animation")
	bool bIsMove {false}; // 是否在移动, 用于动画蓝图的移动判断
	
	UPROPERTY(BlueprintReadWrite, Category = "State|Abilities")
	FHitResult CacheHit; // 用于记录点击行为的结果
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Player")
	TObjectPtr<UMobaHeroAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UMobaBaseAttributeSet> AttributeSet;
	
};
