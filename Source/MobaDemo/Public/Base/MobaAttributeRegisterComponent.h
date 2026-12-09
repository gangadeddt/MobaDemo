#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/ActorComponent.h"
#include "MobaAttributeRegisterComponent.generated.h"

struct FOnAttributeChangeData;

struct FMobaAttributeSubScript
{
	TWeakObjectPtr<UObject> Listener;
	FGameplayAttribute Attribute;
	TFunction<void (const FOnAttributeChangeData&)> Callback;
	bool bPushCurrentValueOnBind = true;
	FDelegateHandle AscHandle;
};

DECLARE_MULTICAST_DELEGATE(FOnAttributeSourceReady);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MOBADEMO_API UMobaAttributeRegisterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMobaAttributeRegisterComponent();
	
	bool EnsureInitialized();
	
	void Bind(UObject* Listener, const FGameplayAttribute& Attribute, 
		TFunction<void (const FOnAttributeChangeData&)> Callback, bool bPushCurrentValueOnBind = true);
	
	void UnBindAll(UObject* Listener);
	
	static UMobaAttributeRegisterComponent* FindForActor(AActor* Actor);
	
	UFUNCTION(BlueprintPure, Category = "AttributeSource")
	bool IsReady() const;
	
	UFUNCTION(BlueprintPure, Category = "AttributeSource")
	UAbilitySystemComponent* GetASC() const { return ASC.Get(); };
	
	FOnAttributeSourceReady OnAttributeSourceReady;
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
private:
	TWeakObjectPtr<UAbilitySystemComponent> ASC;
	TArray<FMobaAttributeSubScript> Pending;
	TArray<FMobaAttributeSubScript> Active;
	bool bReady = false;
	
	UAbilitySystemComponent* ResolveAbilitySystemComponent() const;
	void BindOne(FMobaAttributeSubScript SubScript);
	void FlushPending();
	void RemoveASCHandles();
	void UnBindFromASC();
};
