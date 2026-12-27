// Copyright Fourth Calamity. All Rights Reserved.

using UnrealBuildTool;

public class FourthCalamity : ModuleRules
{
	public FourthCalamity(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
			new string[]
			{
				ModuleDirectory
			}
		);

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"EnhancedInput",
				"GameplayTags",
				"NetCore",
				"UMG",
				"AIModule",
				"NavigationSystem"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Slate",
				"SlateCore",
				"CommonUI",
				"ReplicationGraph",
				"OnlineSubsystem",
				"OnlineSubsystemUtils",
				"HTTP",
				"Json",
				"JsonUtilities"
			}
		);

		// Enable Iris/ReplicationGraph friendly definitions for dedicated server readiness
		if (Target.Type == TargetType.Server)
		{
			PublicDefinitions.Add("FC_DEDICATED_SERVER=1");
		}
		else
		{
			PublicDefinitions.Add("FC_DEDICATED_SERVER=0");
		}
	}
}
