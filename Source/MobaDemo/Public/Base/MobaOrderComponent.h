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
	AttackTarget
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
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Order")
	void SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location);
	
	UFUNCTION(BlueprintCallable, Category = "Order")
	void ClearOrder();
	
	const FMobaOrder& GetOrder() const;
	
private:
	FMobaOrder Order;
	
	AMobaBaseCharacter* GetCharacter() const;
	bool HasOrder() const;
	void HandleOrder();
	void MoveToLocation();
};


