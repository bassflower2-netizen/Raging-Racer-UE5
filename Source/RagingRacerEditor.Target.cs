using UnrealBuildTool;
public class RagingRacerEditorTarget : TargetRules
{
    public RagingRacerEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("RagingRacer");
    }
}
