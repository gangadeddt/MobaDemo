#include "MobaCombatTags.h"

bool CombatTagIsValid(const FGameplayTag& Tag)
{
	return Tag.IsValid() && Tag != CombatTags::None;
}

namespace CombatTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "Combat.None", "None");
}

namespace CombatTags::Command
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Move, "Combat.Command.Move", "Move Command");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "Combat.Command.Attack", "Attack command");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Cast, "Combat.Command.Cast", "One-shot cast command");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Stop, "Combat.Command.Stop", "Stop command");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Dead, "Combat.Command.Dead", "Dead command");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Revive, "Combat.Command.Revive", "Revive command");
}

namespace CombatTags::Intent
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(MoveToLocation, "Combat.Intent.MoveToLocation", "持续移动");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(AttackTarget, "Combat.Intent.AttackTarget", "持续攻击 Persistent Attack!!!");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ToDeath, "Combat.Intent.ToDeath", "死亡");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Revive, "Combat.Intent.Revive", "复活");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Casting, "Combat.Intent.Casting", "施法");
}

namespace CombatTags::State
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Idle, "Combat.State.Idle", "Idle state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Locomotion, "Combat.State.Locomotion", "Locomotion state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Action, "Combat.State.Action", "Occupying action state");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Dead, "Combat.State.Dead", "Dead terminal state");
}

namespace CombatTags::Reason
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(CancelTimeout, "Combat.Reason.CancelTimeout", "Timeout");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InvalidCommand, "Combat.Reason.InvalidCommand", "Command is not valid");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(NotAuthority, "Combat.Reason.NotAuthority", "Command submitted on non-authority");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InvalidTarget, "Combat.Reason.InvalidTarget", "Target is invalid");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InvalidAction, "Combat.Reason.InvalidAction", "Action is invalid");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InvalidCommandInCurrentState, "Combat.Reason.InvalidCommandInCurrentState", "Command is not valid in current state");
}


