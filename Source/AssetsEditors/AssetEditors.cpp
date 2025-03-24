// Copyright Epic Games, Inc. All Rights Reserved.

#include "AssetEditors.h"

#define LOCTEXT_NAMESPACE "FAssetEditorsModule"

void FAssetEditorsModule::StartupModule()
{
	BuildingDataAssetTypeActions = MakeShared<FBuildingDataAssetTypeActions>();
	FAssetToolsModule::GetModule().Get().RegisterAssetTypeActions(BuildingDataAssetTypeActions.ToSharedRef());
}

void FAssetEditorsModule::ShutdownModule()
{
	if (!FModuleManager::Get().IsModuleLoaded("AssetTools")) return;
	FAssetToolsModule::GetModule().Get().UnregisterAssetTypeActions(BuildingDataAssetTypeActions.ToSharedRef());
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FAssetEditorsModule, AssetEditors)

