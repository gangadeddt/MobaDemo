#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MobaPlayerController.generated.h"

struct FInputActionValue;
struct FGameplayTag;
class UInputAction;
class UInputMappingContext;

UCLASS()
class MOBADEMO_API AMobaPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Input|Contexts")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> MoveAction;
	
	void ActivateAbility(const FGameplayTag& AbilityTag);
	void RightClick(const FInputActionValue&);
};
