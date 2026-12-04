#include "Tags/EventTags.h"

namespace Events
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "Events.None", "空");
}

namespace Events::Gameplay
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackConfirm, "Events.Gameplay.AttackConfirm", "攻击落下确认");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UnderAttack, "Events.Gameplay.UnderAttack", "收到攻击");
}