#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace AbilityTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(None);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnStart);
}

namespace AbilityTags::Base
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Move);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
}

namespace AbilityTags::Hero
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(PassiveAbility);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActiveAbility_1);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActiveAbility_2);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActiveAbility_3);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(UniqueAbility);
}
