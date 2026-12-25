using UnrealBuildTool;

public class MobaCombatCore : ModuleRules
{
	public MobaCombatCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"GameplayTags"
			}
		);
		
		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"NavigationSystem"
		});
		
	}
}
