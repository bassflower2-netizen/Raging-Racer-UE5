using UnrealBuildTool;
public class RagingRacer : ModuleRules
{
    public RagingRacer(ReadOnlyTargetRules Target) : base(Target)
    {
        RuntimeDependencies.Add("$(ProjectDir)/Content/DriverPortraits/D01.jpg", StagedFileType.UFS);
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent" });
    }
}
