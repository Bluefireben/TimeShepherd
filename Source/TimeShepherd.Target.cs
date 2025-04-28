// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TimeShepherdTarget : TargetRules
{
	public TimeShepherdTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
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