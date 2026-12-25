using UnrealBuildTool;

public class MobaCombatEditor : ModuleRules
{
    public MobaCombatEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "Engine",
                "UnrealEd",
                "MobaCombatCore",
                "MobaCombatGAS"
            }
        );
    }
}