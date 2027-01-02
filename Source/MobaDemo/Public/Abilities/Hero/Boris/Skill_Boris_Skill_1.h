#pragma once

#include "CoreMinimal.h"
#include "Abilities/MobaCombatAbility_Base.h"
#include "Abilities/Tasks/AbilityTask_BorisDash.h"
#include "Skill_Boris_Skill_1.generated.h"

class UGameplayEffect;

/**
 * 蛮熊冲撞
 */
UCLASS()
class MOBADEMO_API USkill_Boris_Skill_1 : public UMobaCombatAbility_Base
{
	GENERATED_BODY()

public:
	USkill_Boris_Skill_1();
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) override;

protected:
	virtual void CancelAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateCancelAbility) override;
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void Startup() override;
	virtual void TriggerAbility() override;
	virtual void Recovery() override;
	virtual void ExitAbility(bool bCanceled) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Ability")
	TObjectPtr<UAnimMontage> DashMontage; // 启动时和冲锋时播放
	
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Ability")
	TObjectPtr<UAnimMontage> ImpactMontage; // 命中时或到达目标位置时播放

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Skill1")
	float DashDistance = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Skill1")
	float DashSpeed = 1800.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Skill1")
	float ImpactRadius = 250.f;

	UPROPERTY(EditDefaultsOnly, Category = "Combat|Skill1")
	TSubclassOf<UGameplayEffect> DamageEffect;

private:
	UFUNCTION()
	void HandleAttackConform(FGameplayEventData Event);

	UFUNCTION()
	void HandleDashFinished(EBorisDashEndReason Reason);
	
	UFUNCTION()
	void HandleMontageCompleted();
	
	UFUNCTION()
	void HandleMontageInterrupted();

	void StartImpactPhase();
	void ApplyImpactDamageOnce();
	void StopAvatarMovement() const;

	FVector DashDirection = FVector::ZeroVector;
	bool bDashResolved = false; // 冲锋是否已完成
	bool bImpactPhase = false; // 是否为攻击阶段
	bool bImpactDamageApplied = false; // 伤害是否被应用
	bool bCancelRequested = false; // 技能是否被取消
};
