// Fill out your copyright notice in the Description page of Project Settings.

#include "BuildingDataAssetTypeActions.h"
#include "BuildingAssets/BuildingData.h"
#include "BuildingDataEditorToolkit.h"

UClass* FBuildingDataAssetTypeActions::GetSupportedClass() const
{
	return UBuildingData::StaticClass();
}

FText FBuildingDataAssetTypeActions::GetName() const
{
	return INVTEXT("Building Data");
}

FColor FBuildingDataAssetTypeActions::GetTypeColor() const
{
	return FColor::Orange;
}

uint32 FBuildingDataAssetTypeActions::GetCategories()
{
	return EAssetTypeCategories::Misc;
}

void FBuildingDataAssetTypeActions::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	MakeShared<FBuildingDataEditorToolkit>()->InitEditor(InObjects);
}