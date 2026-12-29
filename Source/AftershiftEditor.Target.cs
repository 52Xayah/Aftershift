using UnrealBuildTool;

public class AftershiftEditorTarget : TargetRules
{
    public AftershiftEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("Aftershift");
    }
}
