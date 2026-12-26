// Copyright Fourth Calamity. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class FourthCalamityTarget : TargetRules
{
	public FourthCalamityTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("FourthCalamity");
	}
}
