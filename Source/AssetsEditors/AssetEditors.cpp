// Copyright Epic Games, Inc. All Rights Reserved.

#include "AssetEditors.h"

#define LOCTEXT_NAMESPACE "FAssetEditorsModule"

void FAssetEditorsModule::StartupModule()
{
	BuildingDataAssetTypeActions = MakeShared<FBuildingDataAssetTypeActions>();
	RoadDataAssetTypeActions = MakeShared<FRoadDataAssetTypeActions>();
	auto& AssetToolsModule = FAssetToolsModule::GetModule().Get();
	AssetToolsModule.RegisterAssetTypeActions(BuildingDataAssetTypeActions.ToSharedRef());
	AssetToolsModule.RegisterAssetTypeActions(RoadDataAssetTypeActions.ToSharedRef());
}

void FAssetEditorsModule::ShutdownModule()
{
	if (!FModuleManager::Get().IsModuleLoaded("AssetTools")) return;
	auto& AssetToolsModule = FAssetToolsModule::GetModule().Get();
	AssetToolsModule.UnregisterAssetTypeActions(BuildingDataAssetTypeActions.ToSharedRef());
	AssetToolsModule.UnregisterAssetTypeActions(RoadDataAssetTypeActions.ToSharedRef());
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FAssetEditorsModule, AssetEditors)

