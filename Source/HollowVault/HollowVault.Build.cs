using UnrealBuildTool;

public class HollowVault : ModuleRules
{
    public HollowVault(ReadOnlyTargetRules target) : base(target)
    {
        PrivateDependencyModuleNames.AddRange(new[] { "SlateCore", "RHI" });
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer" });
    }
}
