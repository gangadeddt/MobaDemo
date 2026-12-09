#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MobaAttributeBindable.generated.h"

class UMobaAttributeRegisterComponent;

UINTERFACE()
class UMobaAttributeBindable : public UInterface
{
	GENERATED_BODY()
};

class MOBADEMO_API IMobaAttributeBindable
{
	GENERATED_BODY()

public:
	virtual void BindAttributeSource(UMobaAttributeRegisterComponent* InSource) = 0;
	virtual void UnbindAttributeSource() = 0;
};
