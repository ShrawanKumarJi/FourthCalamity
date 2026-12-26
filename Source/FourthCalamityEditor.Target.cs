// Copyright Fourth Calamity. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class FourthCalamityEditorTarget : TargetRules
{
	public FourthCalamityEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("FourthCalamity");
	}
}
