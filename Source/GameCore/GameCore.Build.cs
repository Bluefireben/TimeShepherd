// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GameCore : ModuleRules
{
	public GameCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.Add(@"C:\Program Files (x86)\Microsoft SDKs\MPI\Include");
		PublicAdditionalLibraries.Add(@"C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64\msmpi.lib");
		
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject",
			"Engine", "InputCore", "GameUtility", "Assets", "AssetEditors", "Grid", "UMG", "AIModule", "Boost"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}