#include "Tags/AbilityTags.h"

namespace AbilityTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None, "AbilityTags.None", "该标记为空标记");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnStart, "AbilityTags.ActivateOnStart", "标记为默认激活技能");
}

namespace AbilityTags::Base
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Move, "AbilityTags.Base.Move", "移动");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack, "AbilityTags.Base.Attack", "普通攻击");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death, "AbilityTags.Base.Death", "死亡");
}

namespace AbilityTags::Hero
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(PassiveAbility, "AbilityTags.Hero.PassiveAbility", "英雄单位的被动技能");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActiveAbility_1, "AbilityTags.Hero.ActiveAbility_1", "英雄单位的技能一");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActiveAbility_2, "AbilityTags.Hero.ActiveAbility_2", "英雄单位的技能二");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActiveAbility_3, "AbilityTags.Hero.ActiveAbility_3", "英雄单位的技能三");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(UniqueAbility, "AbilityTags.Hero.UniqueAbility", "英雄单位的大招");
}
