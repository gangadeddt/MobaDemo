#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_BorisDash.generated.h"

UENUM(BlueprintType)
enum class EBorisDashEndReason : uint8
{
	HitTarget,
	ReachedDistance,
	Blocked
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBorisDashFinished, EBorisDashEndReason, Reason);

/**
 * Boris 技能1 专用冲锋任务: 服务器每帧用角色胶囊 Sweep 位移, 不穿墙;
 * 碰到有效敌人 / 达到最大距离 / 被阻挡 时只触发一次终止回调
 */
UCLASS()
class MOBADEMO_API UAbilityTask_BorisDash : public UAbilityTask
{
	GENERATED_BODY()

public:
	UAbilityTask_BorisDash();

	static UAbilityTask_BorisDash* CreateBorisDash(UGameplayAbility* OwningAbility, const FVector& InDirection, float InDistance, float InSpeed);

	UPROPERTY(BlueprintAssignable)
	FOnBorisDashFinished OnFinished;

	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
protected:
	virtual void Activate() override;
	
private:
	void Finish(EBorisDashEndReason Reason);
	static bool IsValidEnemy(const AActor* Actor, const AActor* OwnerActor);

	FVector Direction = FVector::ZeroVector; // 冲锋的方向
	FVector DashOrigin = FVector::ZeroVector; // 原点
	float TotalDistance = 0.f; // 冲锋的距离
	float Travelled = 0.f; // 已经冲锋的距离
	float Speed = 0.f; // 冲锋的速度
	float ElapsedTime = 0.f;
	float MaxDuration = 0.f; // 用与判断是否被阻拦
	bool bOriginRecorded = false; // 是否记录了原点
	bool bFinished = false; // 是否已完成
};
