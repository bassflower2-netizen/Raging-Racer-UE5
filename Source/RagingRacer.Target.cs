using UnrealBuildTool;
public class RagingRacerTarget : TargetRules
{
    public RagingRacerTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        ExtraModuleNames.Add("RagingRacer");
    }
}
