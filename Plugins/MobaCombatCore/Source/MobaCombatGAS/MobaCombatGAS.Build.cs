using UnrealBuildTool;

public class MobaCombatGAS : ModuleRules
{
    public MobaCombatGAS(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "GameplayTags",
                "GameplayAbilities",
                "GameplayTasks",
                "MobaCombatCore"
            }
        );
    }
}