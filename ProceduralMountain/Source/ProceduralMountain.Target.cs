using UnrealBuildTool;
using System.Collections.Generic;

public class ProceduralMountainTarget : TargetRules
{
	public ProceduralMountainTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;

		ExtraModuleNames.AddRange(new string[] { "ProceduralMountain" });
	}
}
