#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace State
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(None);
}

namespace State::Gameplay
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(AttackWindup);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(AttackBackswing);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
}