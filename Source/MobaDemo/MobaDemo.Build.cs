using UnrealBuildTool;

public class MobaDemo : ModuleRules
{
	public MobaDemo(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"GameplayTasks",
			"GameplayAbilities",
			"UMG",
			"NetCore",
			"Niagara",
			"AssetRegistry",
			"MobaData",
			"MobaCombatCore",
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CombatLog"
		});

	}
}
