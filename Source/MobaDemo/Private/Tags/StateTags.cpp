#include "Tags/StateTags.h"

namespace State
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "State.None", "空状态");
}

namespace State::Gameplay
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(CanDoNothing, "State.Gameplay.CanDoNothing", "啥都不能做");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "State.Gameplay.CanDoNothing", "死亡");
}