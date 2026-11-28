using UnrealBuildTool;

public class ValSerraHD2DTarget : TargetRules
{
	public ValSerraHD2DTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ValSerraHD2D");
	}
}
