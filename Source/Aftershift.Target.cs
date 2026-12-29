using UnrealBuildTool;

public class AftershiftTarget : TargetRules
{
    public AftershiftTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Aftershift");
    }
}
