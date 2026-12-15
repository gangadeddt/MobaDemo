#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MobaUnitAttributeSetInit.generated.h"

UINTERFACE()
class UMobaUnitAttributeSetInit : public UInterface
{
	GENERATED_BODY()
};

/**
 * 继承该接口的 AttributeSet 将默认在 MobaData 中的管理的生命周期中自动处理
 */
class MOBADATA_API IMobaUnitAttributeSetInit
{
	GENERATED_BODY()
	
public:
	/**
	 * 该函数将在初始化化完成后被调用
	 * 如果有些属性需要依赖其它属性且不被默认初始化可以在这里进行赋值
	 */
	virtual void InitAfterDefault() { /** eg: SetHealth(GetMaxHealth) */ };
};
