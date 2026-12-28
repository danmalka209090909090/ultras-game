using UnrealBuildTool;

public class UltrasGameTarget : TargetRules
{
	public UltrasGameTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("UltrasGame");
	}
}
