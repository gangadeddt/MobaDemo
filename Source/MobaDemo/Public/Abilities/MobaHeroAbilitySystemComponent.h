#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Tags/AbilityTags.h"
#include "MobaHeroAbilitySystemComponent.generated.h"

class UMobaBaseAbility;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaHeroAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UMobaHeroAbilitySystemComponent();
	
private:
	/// !!!主要的技能不应该在这里配置而是在具体的英雄单位上配置
	
	// 被动技能
	UPROPERTY(VisibleAnywhere, Category = "Hero|Abilities")
	TObjectPtr<UMobaBaseAbility> PassiveAbility;

	// 主动技能 1
	UPROPERTY(VisibleAnywhere, Category = "Player|Abilities")
	TObjectPtr<UMobaBaseAbility> ActiveAbility_1;
	
	// 主动技能 2
	UPROPERTY(VisibleAnywhere, Category = "Player|Abilities")
	TObjectPtr<UMobaBaseAbility> ActiveAbility_2;
	
	// 主动技能 3
	UPROPERTY(VisibleAnywhere, Category = "Player|Abilities")
	TObjectPtr<UMobaBaseAbility> ActiveAbility_3;
	
	// 必杀
	UPROPERTY(VisibleAnywhere, Category = "Player|Abilities")
	TObjectPtr<UMobaBaseAbility> UniqueAbility;
	
	// TODO 召唤师技能
};
