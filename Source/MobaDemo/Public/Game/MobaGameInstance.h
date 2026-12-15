#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MobaGameInstance.generated.h"

UCLASS()
class MOBADEMO_API UMobaGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;
};
