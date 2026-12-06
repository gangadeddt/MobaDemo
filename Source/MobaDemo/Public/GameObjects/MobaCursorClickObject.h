#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MobaCursorClickObject.generated.h"

class UNiagaraComponent;

UCLASS()
class MOBADEMO_API AMobaCursorClickObject : public AActor
{
	GENERATED_BODY()

public:
	AMobaCursorClickObject();
	
protected:
	virtual void BeginPlay() override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Niagara")
	TObjectPtr<UNiagaraComponent> ClickFX;
	
	UFUNCTION()
	void OnClickFXFinished(UNiagaraComponent* PSystem);
};
