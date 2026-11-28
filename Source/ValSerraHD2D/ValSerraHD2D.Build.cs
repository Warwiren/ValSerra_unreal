using UnrealBuildTool;

public class ValSerraHD2D : ModuleRules
{
	public ValSerraHD2D(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"ProceduralMeshComponent"
		});

		if (Target.bBuildEditor)
		{
			// Orientation des sprites vers la caméra de l'éditeur (hors PIE).
			PrivateDependencyModuleNames.Add("UnrealEd");
		}
	}
}
