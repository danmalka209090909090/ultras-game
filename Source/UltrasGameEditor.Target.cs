using UnrealBuildTool;

public class UltrasGameEditorTarget : TargetRules
{
	public UltrasGameEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("UltrasGame");
	}
}
