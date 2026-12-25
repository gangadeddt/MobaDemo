#include "Tags/StateTags.h"

namespace State
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "State.None", "空状态");
}

namespace State::Gameplay
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackWindup, "State.Gameplay.AttackWindup", "攻击前摇 (可被移动打断, 允许假动作)");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackBackswing, "State.Gameplay.AttackBackswing", "攻击后摇, 不可被移动打断");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "State.Gameplay.Death", "死亡");
}