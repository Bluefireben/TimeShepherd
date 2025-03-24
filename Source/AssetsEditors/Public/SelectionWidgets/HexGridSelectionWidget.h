#pragma once
#include "BuildingEditorUtil/BoundsChecker.h"
#include "BuildingAssets/BuildingData.h"
#include "BuildingAssets/TileData.h"

DECLARE_DELEGATE_TwoParams(FOnTileSelectionChanged, TObjectPtr<UTileData>* /*Pointer to UTileData Slot*/, bool /*IsValid*/)

//Abstract Superclass for various GridPatterns
class SHexGridSelectionWidget : public SCompoundWidget
{
	SLATE_BEGIN_ARGS(SHexGridSelectionWidget)
		{
		}

		SLATE_ARGUMENT(uint8, Radius)
		SLATE_ARGUMENT(UBuildingData*, BuildingData)
		SLATE_EVENT(FOnTileSelectionChanged, OnTileSelectionChanged)
	SLATE_END_ARGS()

	static constexpr uint8 MaxRadius = 4;

	virtual void Construct(const FArguments& InArgs);

	virtual uint8 GetAmountOfHexes() = 0;
	virtual void DrawGrid() = 0;
	//Returns the minimum radius required to display target BuildingData
	void PopulateGridData();
	void UpdateBuildingData();

protected:
	virtual uint8 GetCenterIndex(const EPositionInHex CenterPositionType) const = 0;
	virtual uint8 GetNumHexesInRow(const uint8 Row) const = 0;
	void PopulateGridDataRec(UTileData* CurTileData, uint8 CurTileDataIndex);
	void UpdateBuildingDataRec(const uint8 CurGridDataIndex);
	//Common functionality to avoid repeated code
	FIntVector2 CoordinatesFromIndex(uint8 TileDataIndex) const;
	uint8 IndexFromCoordinates(const uint8 XCoordinate, const uint8 YCoordinate) const;
	static uint8 GetMinimumRadiusCommon(UBuildingData* BuildingData, const FVector2D& CenterPosition, const ESelectionGeometry SelectionGeometry);
	void AddSlotToGridOverlay(const TSharedRef<SOverlay>& Overlay, const uint8 HexIndex, const uint8 Column, const uint8 Row);

	void DrawGridInternal(const uint8 NumRows, const TFunction<uint8(const uint8 CurRow)>& StartColCalc);

	TArray<TObjectPtr<UTileData>> GridData;
	UBuildingData* BuildingData = nullptr;
	static constexpr uint8 HexHeight = 100;
	static constexpr uint8 HexWidth = 90;

	uint8 Radius = 1;
	uint8 SelectedIndex = MAX_uint8; //To avoid blocking first selection (e.g. 0 == 0 so Index 0 can't be selected)
	uint8 CenterIndex = 0;
	FOnTileSelectionChanged OnTileSelectionChanged;

	const FButtonStyle& GetHexButtonStyle(const uint8 Index) const;
	virtual FReply OnClicked(const uint8 HexIndex);

	TFunction<TArray<uint8>(const uint8)> GetNeighborIndicesFunction;
	TArray<uint8> GetNeighborIndices(const uint8 HexIndex) const;
	TArray<uint8> GetNeighborIndicesHex(const uint8 HexIndex, const uint8 NumRows, const uint8 CornerRowIndex) const;
	TArray<uint8> GetNeighborIndicesRDiag(const uint8 HexIndex) const;
	TArray<uint8> GetNeighborIndicesLDiag(const uint8 HexIndex) const;
};
