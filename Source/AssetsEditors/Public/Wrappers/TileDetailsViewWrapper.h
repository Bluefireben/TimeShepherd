#pragma once
#include "BuildingAssets/BuildingData.h"
#include "BuildingAssets/TileData.h"

DECLARE_DELEGATE(FOnModifyTileStructure)

class STileDetailsView final : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(STileDetailsView)
		{
		}
		SLATE_ARGUMENT(UBuildingData*, BuildingData) //Only needed to parent new Tiles
		SLATE_EVENT(FOnModifyTileStructure, OnModifyTileStructure)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	void UpdateTileDetailsView(TObjectPtr<UTileData>* NewTileDataSlot, bool IsCenter);

private:
	UBuildingData* BuildingData = nullptr;
	TObjectPtr<UTileData>* CurrentSlot = nullptr;
	FOnModifyTileStructure OnModifyTileStructure;

	TSharedRef<SWidget> GetTileCreationTab();
	TSharedRef<SWidget> GetTileEditorTab(bool IsCenter);
};
