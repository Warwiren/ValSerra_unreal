using UnrealBuildTool;

public class ValSerraHD2DEditorTarget : TargetRules
{
	public ValSerraHD2DEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ValSerraHD2D");
	}
}
