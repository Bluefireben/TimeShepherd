#pragma once
#include "BuildingAssets/TileData.h"
#include "SelectionWidgets/HexGridSelectionWidget.h"
#include "Widgets/Input/SSlider.h"

DECLARE_DELEGATE_TwoParams(FOnTileSelectionChanged, TObjectPtr<UTileData>* /*Pointer to UTileData Slot*/, bool /*IsValid*/)

class SHexGridSelectionWidgetWrapper final : public SCompoundWidget
{
	SLATE_BEGIN_ARGS(SHexGridSelectionWidgetWrapper)
		{
		}
		SLATE_ARGUMENT(UBuildingData*, BuildingData)
		SLATE_EVENT(FOnTileSelectionChanged, OnTileSelectionChanged)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	void OnModifyTileStructure();
	uint8 Radius;

private:
	FOnTileSelectionChanged OnTileSelectionChanged;

	UBuildingData* BuildingData = nullptr;
	TSharedPtr<SHexGridSelectionWidget> CurrentSelectionWidget;
	TSharedPtr<SSlider> RadiusSlider;
	TSharedPtr<SBox> GridBox;

	uint8 GetMinimumRadius() const;
	void RedrawGrid();
};
