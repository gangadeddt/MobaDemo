#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MobaBaseInterface.generated.h"

class UMobaBaseAttributeSet;

UINTERFACE()
class UMobaBaseInterface : public UInterface
{
	GENERATED_BODY()
};

class MOBADEMO_API IMobaBaseInterface
{
	GENERATED_BODY()

public:
	// 获取当前对象的半径
	virtual float GetRadius() const = 0;
	
	// 获取属性集
	virtual UMobaBaseAttributeSet* GetAttributeSet() const = 0;
	
	// 是否存活
	virtual bool IsAlive() = 0;
};
