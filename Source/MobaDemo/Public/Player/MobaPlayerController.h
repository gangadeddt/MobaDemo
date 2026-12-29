#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MobaPlayerController.generated.h"

class UMobaCombatComponent;
class AMobaCursorClickObject;
class UNiagaraSystem;
struct FInputActionValue;
struct FGameplayTag;
class UInputAction;
class UInputMappingContext;

UCLASS()
class MOBADEMO_API AMobaPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "State|Abilities")
	FHitResult CacheHit; // 移动目标点

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Niagara")
	TSubclassOf<AMobaCursorClickObject> CursorClickClass;
	
private:
	void RightClick(const FInputActionValue&);
	void Choose(const FInputActionValue&);
	void Stop(const FInputActionValue&);
	void ReleaseSkill_1(const FInputActionValue&);
	void SetHUDTarget(AActor* Target);
	UMobaCombatComponent* GetCombatComponent() const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Contexts")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> MoveAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> ChooseAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> StopAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> SkillAction_1;
};
