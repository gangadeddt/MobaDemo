#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MobaOrderComponent.generated.h"

class AMobaBaseCharacter;

UENUM(BlueprintType)
enum class EMobaOrderType : uint8
{
	None,
	MoveToLocation,
	MoveAndAttack
};

USTRUCT(BlueprintType)
struct FMobaOrder
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadOnly)
	EMobaOrderType Type = EMobaOrderType::None;
	
	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<AActor> Target;
	
	UPROPERTY(BlueprintReadOnly)
	FVector Location = FVector::ZeroVector;
};

/**
 * 设置和确定行为意图的组件
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaOrderComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobaOrderComponent();
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Order")
	void SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location);
	
	UFUNCTION(BlueprintCallable, Category = "Order")
	void ClearOrder();
	
	UFUNCTION(BlueprintCallable, Category = "Order")
	const FMobaOrder& GetOrder() const;
	
	void NotifyOnAttackConfirmed();
	
private:
	FMobaOrder Order;
	double NextAttackTime = 0.0;
	double PendingAttackStart = 0.0;
	double LastMoveSendTime = -1.0;
	double LastChaseSendTime = -1.0;
	
	AMobaBaseCharacter* GetCharacter() const;
	bool HasOrder() const;
	void HandleOrder();
	void MoveToLocation();
	void MoveAndAttack();
};


