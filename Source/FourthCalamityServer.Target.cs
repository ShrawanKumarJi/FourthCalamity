// Copyright Fourth Calamity. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

[SupportedPlatforms(UnrealPlatformClass.Server)]
public class FourthCalamityServerTarget : TargetRules
{
	public FourthCalamityServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		bUseLoggingInShipping = true;
		ExtraModuleNames.Add("FourthCalamity");
	}
}
