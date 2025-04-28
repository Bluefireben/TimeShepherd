// Fill out your copyright notice in the Description page of Project Settings.

#include "RoadDataAssetTypeActions.h"
#include "BuildingAssets/RoadData.h"
#include "RoadDataEditorToolkit.h"

UClass* FRoadDataAssetTypeActions::GetSupportedClass() const
{
	return URoadData::StaticClass();
}

FText FRoadDataAssetTypeActions::GetName() const
{
	return INVTEXT("Road Data");
}

FColor FRoadDataAssetTypeActions::GetTypeColor() const
{
	return FColor::Orange;
}

uint32 FRoadDataAssetTypeActions::GetCategories()
{
	return EAssetTypeCategories::Misc;
}

void FRoadDataAssetTypeActions::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	MakeShared<FRoadDataEditorToolkit>()->InitEditor(InObjects);
}