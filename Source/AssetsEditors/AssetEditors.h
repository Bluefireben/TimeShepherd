// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "BuildingDataAssetTypeActions.h"
#include "Modules/ModuleManager.h"

class FAssetEditorsModule final : public IModuleInterface
{
public:
	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	TSharedPtr<FBuildingDataAssetTypeActions> BuildingDataAssetTypeActions;
};
