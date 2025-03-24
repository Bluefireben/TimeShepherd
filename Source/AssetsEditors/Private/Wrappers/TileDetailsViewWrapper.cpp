#include "Wrappers/TileDetailsViewWrapper.h"
#include "BuildingDataEditorToolkit.h"

void STileDetailsView::Construct(const FArguments& InArgs)
{
	BuildingData = InArgs._BuildingData;
	OnModifyTileStructure = InArgs._OnModifyTileStructure;
}

void STileDetailsView::UpdateTileDetailsView(TObjectPtr<UTileData>* NewTileDataSlot, const bool IsCenter)
{
	CurrentSlot = NewTileDataSlot;
	ChildSlot[
		*NewTileDataSlot ? GetTileEditorTab(IsCenter) : GetTileCreationTab()
		];
}


TSharedRef<SWidget> STileDetailsView::GetTileCreationTab()
{
	return SNew(SButton)
		.Text(FText::FromString("Create Tile"))
		.OnClicked_Lambda([this]
		{
			*CurrentSlot = NewObject<UTileData>(BuildingData);
			ChildSlot[
				GetTileEditorTab(false)
			];
			OnModifyTileStructure.Execute();
			return FReply::Handled();
		});
}

TSharedRef<SWidget> STileDetailsView::GetTileEditorTab(const bool IsCenter)
{
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	FDetailsViewArgs TileDetailsViewArgs;
	TileDetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
	const TSharedRef<IDetailsView> SelectedTileDetailsView = PropertyEditorModule.CreateDetailView(TileDetailsViewArgs);
	SelectedTileDetailsView->SetObject(*CurrentSlot);
	return SNew(SGridPanel)
		+ SGridPanel::Slot(0, 0)
		[
			SelectedTileDetailsView
		]
		+ SGridPanel::Slot(0, 1)
		[
			SNew(SButton)
			.Text(FText::FromString("Delete Tile"))
			.IsEnabled(!IsCenter)
			.OnClicked_Lambda([=, this]
			{
				*CurrentSlot = nullptr;
				ChildSlot[
					GetTileCreationTab()
					];
				OnModifyTileStructure.Execute();
				return FReply::Handled();
			})
		];
}
