// Fill out your copyright notice in the Description page of Project Settings.

#include "RoadDataEditorToolkit.h"

#include "Widgets/Docking/SDockTab.h"
#include "Wrappers/BuildingDataDetailsViewWrapper.h"

void FRoadDataEditorToolkit::InitEditor(const TArray<UObject*>& InObjects)
{
	RoadData = Cast<URoadData>(InObjects[0]);

	const TSharedRef<FTabManager::FLayout> Layout = FTabManager::NewLayout("RoadDataEditorLayout")
		->AddArea
		(
			FTabManager::NewPrimaryArea()->SetOrientation(Orient_Horizontal)
			                             ->Split
			                             (
				                             FTabManager::NewStack()
				                             ->SetSizeCoefficient(0.5)
				                             ->AddTab("RoadDataDetailsTab", ETabState::OpenedTab)
			                             )
			                             ->Split
			                             (
				                             FTabManager::NewStack()
				                             ->SetSizeCoefficient(0.5)
				                             ->AddTab("TileDetailsTab", ETabState::OpenedTab)
			                             )
		);
	InitAssetEditor(EToolkitMode::Standalone, {}, "RoadDataEditor", Layout, true, true, InObjects);
}

bool FRoadDataEditorToolkit::CloseWindow(const EAssetEditorCloseReason InCloseReason)
{
	//TODO Keep for Updating BuildingData or delete?
	return FAssetEditorToolkit::CloseWindow(InCloseReason);
}

void FRoadDataEditorToolkit::RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FAssetEditorToolkit::RegisterTabSpawners(InTabManager);
	WorkspaceMenuCategory = InTabManager->AddLocalWorkspaceMenuCategory(INVTEXT("Road Data Editor"));

	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;

	InTabManager->RegisterTabSpawner("RoadDataDetailsTab", FOnSpawnTab::CreateLambda([=, this](const FSpawnTabArgs&)
				{
					FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
					const TSharedRef<IDetailsView> RoadDataDetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
					RoadDataDetailsView->SetObjects(TArray<UObject*>{RoadData});

					return SNew(SDockTab)
						[
							RoadDataDetailsView
						];
				}))
				.SetDisplayName(INVTEXT("Properties"))
				.SetGroup(WorkspaceMenuCategory.ToSharedRef());

	InTabManager->RegisterTabSpawner("TileDetailsTab", FOnSpawnTab::CreateLambda([=, this](const FSpawnTabArgs&)
				{
					FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
					const TSharedRef<IDetailsView> TileDetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
					TileDetailsView->SetObjects(TArray<UObject*>{RoadData->Tiles[0]});

					return SNew(SDockTab)
						[
							TileDetailsView
						];
				}))
				.SetDisplayName(INVTEXT("Tile"))
				.SetGroup(WorkspaceMenuCategory.ToSharedRef());
}

void FRoadDataEditorToolkit::UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
	FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);
	InTabManager->UnregisterTabSpawner("RoadDataDetailsTab");
	InTabManager->UnregisterTabSpawner("TileDetailsTab");
}
