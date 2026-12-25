#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Ports/MobaCombatTargetingPort.h"
#include "MobaBaseTargetingPort.generated.h"

class AMobaBaseCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaBaseTargetingPort : public UActorComponent, public IMobaCombatPort_Targeting
{
	GENERATED_BODY()

public:
	UMobaBaseTargetingPort();

	virtual FMobaCombatReachResult QueryBasicAttackReach(AActor* Target) const override;
	virtual void AttackWhenReached(AActor* Target) const override;
};
