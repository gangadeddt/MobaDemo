#pragma once

#include "MobaCombatSnapshot.h"
#include "MobaCombatTypes.h"
#include "Components/ActorComponent.h"
#include "Planner/MobaCombatIntentStore.h"
#include "Planner/MobaCombatPlanner.h"
#include "States/MobaCombatStateMachine.h"
#include "MobaCombatComponent.generated.h"

class IMobaCombatPort_Action;
class IMobaCombatPort_Targeting;
struct FMobaCombatCommand;
struct FMobaCombatRequest_Locomotion;
struct FMobaCombatActionContext;

UCLASS(ClassGroup=(MobaCombat), meta=(BlueprintSpawnableComponent))
class MOBACOMBATCORE_API UMobaCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobaCombatComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	// 提交命令 仅且应当由服务器或 AI 调用, 如无特殊需求应该调用封装好的实现
	FMobaCombatSubmitResult SubmitCommandWithAuthority(const FMobaCombatCommand& Command);
	
	// 获取当前状态的快照
	FMobaCombatSnapshot GetSnapshot() const;
	
	// 设置状态机的移动端口, 如务必要本组件会自动加载;
	// 挂载该组件的 Owner 只需要确保持有 UMobaCombatCharacterLocomotionPort 组件就行, 无需主动调用;
	// 仅当默认实现不满足要求时, 可以选择自主实现 IMobaCombatLocomotionPort, 然后调用该函数来覆盖默认实现;
	void SetLocomotionPort(IMobaCombatPort_Locomotion* InPort);
	
	// 设置用于确定目标位置的端口, 组件内部会使用该端口来确定要抵达的目标位置
	void SetTargetingPort(IMobaCombatPort_Targeting* InPort);
	
	// 添加行为
	void AddActionPort(TScriptInterface<IMobaCombatPort_Action> Action);
	
	// 设置普通攻击的行为类型, 请确保在添加对应的行为后再执行此操作
	void SetNormalAttackActionType(const FGameplayTag& Type);
	
	// 设置死亡行为的类型
	void SetDeathActionType(const FGameplayTag& Type);
	
	// ~Start 封装好的操作 外部如无特定实现选择这些就 ok
	
	// 移动到 Location
	
	void RequestMoveTo(const FVector& Location);
	
	// 立即停止当前行为
	void RequestStop();
	
	// 移动到自身攻击范围内再进行攻击
	void RequestAttackTarget(AActor* Target, const FGameplayTag& ActionType);
	
	// 死亡
	void RequestDeath();
	
	//重生
	void RequestRevival();
	
	// 施法
	void RequestCast(const FGameplayTag& ActionType, AActor* Target = nullptr, const FVector& Location = FVector::ZeroVector, const FVector& Direction = FVector::ZeroVector);
	
	void FaceActionTarget(const AActor* Target);
	
	// ~End 封装好的操作
	
	static constexpr float DefaultMoveAcceptanceRadius = 5.f; // 抵达目标点所允许的容差
	static constexpr float DefaultRefreshAttackTargetPeriod = 0.1f; // 多长时间更新一次目标信息
	static constexpr float DefaultThresholdDistance = 1.f; // 用于判断是否需要更新攻击目标信息的阈值
	
private:
	// 计算判断下一个状态并进行变换
	void EvaluatePlannedTransition(FMobaCombatEvent_Locomotion* Event);
	
	// ~Start RPC
	
	UFUNCTION(Server, Reliable)
	void Server_RequestMoveTo(const FVector& Location);
	
	UFUNCTION(Server, Reliable)
	void Server_RequestStop();
	
	UFUNCTION(Server, Reliable)
	void Server_RequestAttack(AActor* Target, const FGameplayTag& ActionType);
	
	UFUNCTION(Server, Reliable)
	void Server_RequestDeath();
	
	UFUNCTION(Server, Reliable)
	void Server_RequestRevival();
	
	UFUNCTION(Server, Reliable)
	void Server_RequestCast(const FGameplayTag& ActionType, AActor* Target, const FVector& Location, const FVector& Direction);
	
	UFUNCTION(Client, Reliable)
	void Client_StartPredictedMove(const FVector& Location, float AcceptanceRadius, float WaypointRadius = 15.f);
	
	UFUNCTION(Client, Reliable)
	void Client_StopPredictedMove();
	
	UFUNCTION(Client, Reliable)
	void Client_TryActiveAction(const FMobaCombatActionContext& Request);
	
	// ~End RPC
	
	// ~Start Private Implementation
	
	void SubmitMoveToOnAuthority(const FVector& Location);
	void SubmitStopOnAuthority();
	void SubmitAttackOnAuthority(AActor* Target, const FGameplayTag& ActionType);
	void SubmitDeathOnAuthority();
	void SubmitRevivalOnAuthority();
	void SubmitCastOnAuthority(const FGameplayTag& ActionType, AActor* Target, const FVector& Location, const FVector& Direction);
	
	// ~End Private Implementation
	
	// ~Start Utils
	
	void CacheLocation();
	void HandleStateMachineEventCallback(const FMobaCombatEvent_Locomotion& Event);
	EMobaCombatStartActionResult TryActiveAction(FMobaCombatActionContext& Request);
	void TryCancelActiveAction();
	
	UFUNCTION(Client, Reliable)
	void Client_ApplyActionFacing(FRotator Facing);
	
	TScriptInterface<IMobaCombatPort_Action> FindActionByType(const FGameplayTag& ActionType);
	bool HasAction(const FGameplayTag& ActionType);
	
	// ~End Utils
	
	// ~Start Event Handle
	
	void HandleEvent_Action(const FMobaCombatEvent_Action& Event);
	
	// ~End Event Handle
	
	FMobaCombatStateMachine StateMachine;
	FMobaCombatIntentStore IntentStore;
	FMobaCombatPlanner Planner;
	IMobaCombatPort_Targeting* TargetingPort = nullptr;
	
	UPROPERTY(Replicated)
	TArray<TScriptInterface<IMobaCombatPort_Action>> ActionMap;
	
	FGameplayTag NormalAttackActionType; // 普通攻击行为类型
	FGameplayTag DeathActionType; // 死亡行为类型
	bool bPendingActionEvaluation = false;
	TWeakInterfacePtr<IMobaCombatPort_Action> ActiveActionPort;
	FGameplayTag ActiveActionType;
	
	float AccumulativeTime = 0.f; // 更新攻击目标信息的累计时间
	FVector CachedTargetLocation = FVector::ZeroVector; // 缓存的目标位置地点
	bool bHasBindNormalAttackEvent = false;
};
