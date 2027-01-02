#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "MobaCombatAbilitySystemComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBACOMBATGAS_API UMobaCombatAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;
	bool IsReady() const { return bReady; }
	
protected:
	virtual void OnRep_ActivateAbilities() override;
	void SetAbilityCurrentActorInfo(const UGameplayAbility* Ability) const;
	
private:
	bool bReady = false; // Owner 和 Avatar 是否准备就绪
};
