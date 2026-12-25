#pragma once

#include "Components/ActorComponent.h"
#include "Ports/MobaCombatLocomotionPort.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "MobaCombatCharacterLocomotionPort.generated.h"

class UCharacterMovementComponent;
class UNavigationPath;
class ACharacter;

/**
 * 默认的移动接口实现
 */
UCLASS(ClassGroup=(MobaCombat), meta=(BlueprintSpawnableComponent))
class MOBACOMBATCORE_API UMobaCombatCharacterLocomotionPort : public UActorComponent, public IMobaCombatPort_Locomotion
{
	GENERATED_BODY()

public:
	UMobaCombatCharacterLocomotionPort();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual EMobaCombatStartState_Locomotion StartMove(const FMobaCombatRequest_Locomotion& Request) override;
	virtual void StopMove() override;
	virtual void SetEventCallBack(FMobaCombatEventCallback_Locomotion Callback_Locomotion) override;
	
private:
	void StopMoveHandle(UCharacterMovementComponent* MovementComponent, const EMobaCombatEventType_Locomotion& EventType, const FGameplayTag& Reason = MobaCombatTags::None);
	void SetPath(const UNavigationPath* Path);
	void ClearPath();
	TOptional<FVector> QueryNextPoint(); // 查询下一个可用的路径点
	TOptional<FVector> QueryCurrentPoint(); // 查询下一个可用的路径点
	
	TWeakObjectPtr<ACharacter> Character;
	FMobaCombatRequest_Locomotion CurrentRequest;
	FMobaCombatEventCallback_Locomotion EventCallback;
	bool bIsMoving = false;
	float BestDistance = 0.f;
	float TimeWithoutProgress = 0.f;
	
	TArray<FVector> PathPoints;
	TArray<FVector>::SizeType PathPointIndex = 0;
	
	static constexpr float ProgressEpsilon = 1.f; // 每次移动至少接近目标 1cm 才算有进展
	static constexpr float NoProgressTimeout = 1.5f; // 1.5s 没有进展就算 Blocked
};
