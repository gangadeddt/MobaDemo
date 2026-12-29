#include "ActionTags.h"

namespace CombatTags::Action
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(NormalAttack, "Combat.Ability.NormalAttack", "normal attack")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ToDeath, "Combat.Ability.ToDeath", "ToDeath")
}

namespace CombatTags::Events
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackConform, "Combat.Events.AttackConform", "attack conform")
}

