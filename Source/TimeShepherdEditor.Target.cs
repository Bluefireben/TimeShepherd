// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TimeShepherdEditorTarget : TargetRules
{
	public TimeShepherdEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("GameCore");
		ExtraModuleNames.Add("GameUtility");
		ExtraModuleNames.Add("Assets");
		ExtraModuleNames.Add("AssetEditors");
		ExtraModuleNames.Add("Grid");
		ExtraModuleNames.Add("Testing");
	}
}