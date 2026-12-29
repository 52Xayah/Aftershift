using UnrealBuildTool;

public class Aftershift : ModuleRules
{
    public Aftershift(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {"Core", "CoreUObject", "Engine", "InputCore"});
        PrivateDependencyModuleNames.Add("SlateCore");
    }
}
