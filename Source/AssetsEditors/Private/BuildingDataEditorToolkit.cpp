// Fill out your copyright notice in the Description page of Project Settings.

#include "BuildingDataEditorToolkit.h"

#include "Widgets/Docking/SDockTab.h"
#include "Wrappers/BuildingDataDetailsViewWrapper.h"

void FBuildingDataEditorToolkit::InitEditor(const TArray<UObject*>& InObjects)
{
	BuildingData = Cast<UBuildingData>(InObjects[0]);

	const TSharedRef<FTabManager::FLayout> Layout = FTabManager::NewLayout("BuildingDataEditorLayout")
		->AddArea
		(
			FTabManager::NewPrimaryArea()->SetOrientation(Orient_Horizontal)
			                             ->Split
			                             (
				                             FTabManager::NewStack()
				                             ->SetSizeCoefficient(0.3)
				                             ->AddTab("BuildingDataDetailsTab", ETabState::OpenedTab)
			                             )
			                             ->Split
			                             (
				                             FTabManager::NewStack()
				                             ->SetSizeCoefficient(0.4)
				                             ->AddTab("TileSelectionTab", ETabState::OpenedTab)
			                             )
			                             ->Split
			                             (
				                             FTabManager::NewStack()
				                             ->SetSizeCoefficient(0.3)
				                             ->AddTab("SelectedTileDetailsTab", ETabState::OpenedTab)
			                             )
		);
	InitAssetEditor(EToolkitMode::Standalone, {}, "BuildingDataEditor", Layout, true, true, InObjects);
}

bool FBuildingDataEditorToolkit::CloseWindow(const EAssetEditorCloseReason InCloseReason)
{
	//TODO Keep for Updating BuildingData or delete?
	return FAssetEditorToolkit::CloseWindow(InCloseReason);
}

void FBuildingDataEditorToolkit::RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FAssetEditorToolkit::RegisterTabSpawners(InTabManager);
	WorkspaceMenuCategory = InTabManager->AddLocalWorkspaceMenuCategory(INVTEXT("Building Data Editor"));

	InTabManager->RegisterTabSpawner("BuildingDataDetailsTab", FOnSpawnTab::CreateLambda([=, this](const FSpawnTabArgs&)
	            {
		            return SNew(SDockTab)
			            [
				            SNew(SBuildingDataDetailsViewWrapper)
				            .BuildingData(BuildingData)
				            .OnCenterTypeChange_Lambda([this] { HexGridSelectionWidget->OnModifyTileStructure(); })
			            ];
	            }))
	            .SetDisplayName(INVTEXT("Properties"))
	            .SetGroup(WorkspaceMenuCategory.ToSharedRef());

	InTabManager->RegisterTabSpawner("TileSelectionTab", FOnSpawnTab::CreateLambda([=, this](const FSpawnTabArgs&)
	            {
		            return SNew(SDockTab)
			            [
				            SAssignNew(HexGridSelectionWidget, SHexGridSelectionWidgetWrapper)
				            .BuildingData(BuildingData)
				            .OnTileSelectionChanged_Lambda([this] (TObjectPtr<UTileData>* NewSlot, const bool IsCenter)
				            {
								SelectedTileDetailsView->UpdateTileDetailsView(NewSlot, IsCenter);
				            })
			            ];
	            }))
	            .SetDisplayName(INVTEXT("Tile Selection"))
	            .SetGroup(WorkspaceMenuCategory.ToSharedRef());

	InTabManager->RegisterTabSpawner("SelectedTileDetailsTab", FOnSpawnTab::CreateLambda([=, this](const FSpawnTabArgs&)
	            {
		            return SNew(SDockTab)
			            [
				            SAssignNew(SelectedTileDetailsView, STileDetailsView)
				            .BuildingData(BuildingData)
				            .OnModifyTileStructure_Lambda([this] { HexGridSelectionWidget->OnModifyTileStructure(); })
			            ];
	            }))
	            .SetDisplayName(INVTEXT("Selected Tile"))
	            .SetGroup(WorkspaceMenuCategory.ToSharedRef());
}

void FBuildingDataEditorToolkit::UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);
	InTabManager->UnregisterTabSpawner("BuildingDataDetailsTab");
	InTabManager->UnregisterTabSpawner("TileSelectionTab");
	InTabManager->UnregisterTabSpawner("SelectedTileDetailsTab");
}
