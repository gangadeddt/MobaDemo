#pragma once

#include "Abilities/GameplayAbility.h"
#include "Ports/MobaCombatActionPort.h"
#include "MobaCombatAbility_Base.generated.h"

/**
 * Moba 主动技能的能力基类
 */
UCLASS()
class MOBACOMBATGAS_API UMobaCombatAbility_Base : public UGameplayAbility, public IMobaCombatPort_Action
{
	GENERATED_BODY()
	
public:
	UMobaCombatAbility_Base();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	// ~IMobaCombatPort_Action
	virtual EMobaCombatActionPhase GetCurrentState() const override { return CurrentState; }
	virtual FGameplayTag GetActionType() const override { return ActionType; }
	virtual FMobaCombatActionInfo GetActionInfo() const override;
	virtual EMobaCombatStartActionResult StartAction(const FMobaCombatActionContext& Request) override;
	virtual void CancelAction() override;
	virtual void SetEventCallback(const FMobaCombatEventCallback_Action& Callback) override;
	// ~IMobaCombatPort_Action
	
protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	// 进入能力, 一般在这里处理好所有数据相关信息, 校验等; 
	// return false 则能力会直接结束
	virtual bool EnterAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);
	// 能力开始阶段, 监听任务, 蒙太奇播放等
	virtual void Startup();
	// 触发阶段, 该阶段应该是能力已经被触发, 用于处理多段能力的前后摇的分界点
	virtual void TriggerAbility();
	// 后摇恢复阶段, 在这里标记能力进入后摇阶段, 如支持取消后摇, 这里应该是不妨碍技能实际效果的处理
	virtual void Recovery();
	// 标志能力结束, 会在 EndAbility 中被调用
	virtual void ExitAbility(bool bCanceled);
	virtual void TriggerCallbackByPhase(const EMobaCombatActionPhase& Phase);
	void TriggerCallback(const FMobaCombatEvent_Action& Event) const;
	virtual EMobaCombatStartActionResult TryActivateSelf(bool bAllowRemoteActivation = true) const;
	void PackActionContext(const FMobaCombatActionContext& Context);
	bool ContextIsValid() const;
	
	EMobaCombatActionPhase CurrentState = EMobaCombatActionPhase::None;
	TArray<FMobaCombatEventCallback_Action> Callbacks;
	FGameplayTag ActionType;
	bool bNeedTriggerLocally = false; // 是否需要本地执行
	int32 Sequence = INDEX_NONE;
	
	UPROPERTY(ReplicatedUsing=OnRep_ActionContext)
	FMobaCombatActionContext ActionContext;
	bool bWaitingForContext = true; // 客户端是否等待 Context 同步
	
	UFUNCTION()
	virtual void OnRep_ActionContext();
};
