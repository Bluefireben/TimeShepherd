#include "SelectionWidgets/HexGridSelectionWidget.h"
#include "BuildingDataEditorToolkit.h"
#include "DataStructures/ZipContainer.h"
#include "CommonUtil/CustomLogs.h"

void SHexGridSelectionWidget::Construct(const FArguments& InArgs)
{
	Radius = InArgs._Radius;
	OnTileSelectionChanged = InArgs._OnTileSelectionChanged;
	BuildingData = InArgs._BuildingData;
	CenterIndex = GetCenterIndex(BuildingData->CenterPositionType);

	GridData.SetNum(GetAmountOfHexes()); //Create ArraySlots
	PopulateGridData(); //Load Tiles into Grid
	DrawGrid(); //Create UI
}

void SHexGridSelectionWidget::PopulateGridData()
{
	const auto CenterTile = BuildingData->Tiles[0];
	PopulateGridDataRec(CenterTile, CenterIndex);
}

void SHexGridSelectionWidget::UpdateBuildingData()
{
	BuildingData->Tiles = TArray<UTileData*>(); //Reset TilesArray
	UpdateBuildingDataRec(CenterIndex);
}

void SHexGridSelectionWidget::PopulateGridDataRec(UTileData* CurTileData, const uint8 CurTileDataIndex)
{
	GridData[CurTileDataIndex] = CurTileData;

	for (const auto [Neighbor, NeighborIndex] : TZipContainer(CurTileData->Neighbors, GetNeighborIndices(CurTileDataIndex)))
	{
		if (!Neighbor || GridData.Contains(Neighbor)) continue;
		checkf(NeighborIndex != MAX_uint8, TEXT("NeighborIndex OutOfBounds during Grid Population"))
		PopulateGridDataRec(Neighbor, NeighborIndex);
	}
}

void SHexGridSelectionWidget::UpdateBuildingDataRec(const uint8 CurGridDataIndex)
{
	LOG_DEBUG("Grid Entries")
	for (auto GridEntry : GridData)
	{
		LOG_DEBUG("GridEntry: %p", GridEntry.Get())
	}
	const auto CurTileData = GridData[CurGridDataIndex];
	BuildingData->Tiles.Add(CurTileData);

	const auto NeighborIndices = GetNeighborIndices(CurGridDataIndex);
	for (uint8 NeighborPos = 0; NeighborPos < 6; NeighborPos++)
	{
		const auto NeighborGridDataIndex = NeighborIndices[NeighborPos];
		if (NeighborGridDataIndex == MAX_uint8)
		{
			CurTileData->Neighbors[NeighborPos] = nullptr;
			continue;
		}
		const auto Neighbor = GridData[NeighborGridDataIndex];
		if (BuildingData->Tiles.Contains(Neighbor)) continue;
		CurTileData->Neighbors[NeighborPos] = Neighbor;
		if (Neighbor)
		{
			Neighbor->Neighbors[(NeighborPos + 3) % 6] = CurTileData;
			UpdateBuildingDataRec(NeighborGridDataIndex);
		}
	}
}

FIntVector2 SHexGridSelectionWidget::CoordinatesFromIndex(uint8 TileDataIndex) const
{
	auto RowIndex = 0;
	while (TileDataIndex >= GetNumHexesInRow(RowIndex))
	{
		TileDataIndex -= GetNumHexesInRow(RowIndex);
		RowIndex++;
	}
	return FIntVector2(TileDataIndex, RowIndex);
}

uint8 SHexGridSelectionWidget::IndexFromCoordinates(const uint8 XCoordinate, const uint8 YCoordinate) const
{
	uint8 TileDataIndex = 0;
	for (uint8 Row = 0; Row < YCoordinate; Row++)
	{
		TileDataIndex += GetNumHexesInRow(Row);
	}
	return TileDataIndex + XCoordinate;
}

uint8 SHexGridSelectionWidget::GetMinimumRadiusCommon(UBuildingData* BuildingData,
                                                      const FVector2D& CenterPosition, const ESelectionGeometry SelectionGeometry)
{
	TArray<FVector2D> TilePositions = HexGeometry::GetTilePositions(BuildingData->Tiles[0], CenterPosition);

	for (uint8 MinimumRadius = 4; MinimumRadius > 0; MinimumRadius--)
	{
		FBoundsChecker::Calibrate(MinimumRadius, SelectionGeometry);
		for (auto TilePosition : TilePositions)
		{
			if (!FBoundsChecker::CheckPosition(TilePosition)) return MinimumRadius + 1;
		}
	}
	return 1; //Lowest possible radius if no outliers were found
}

void SHexGridSelectionWidget::AddSlotToGridOverlay(const TSharedRef<SOverlay>& Overlay, const uint8 HexIndex, const uint8 Column,
                                                   const uint8 Row)
{
	Overlay->AddSlot()
	[
		SNew(SButton)
		.ButtonStyle(&GetHexButtonStyle(HexIndex))
		.RenderTransform(FSlateRenderTransform(
			FVector2f(Column * HexWidth / 2, Row * HexHeight * 3 / 4)))
		.OnClicked(this, &SHexGridSelectionWidget::OnClicked, HexIndex)
	];
}

void SHexGridSelectionWidget::DrawGridInternal(const uint8 NumRows, const TFunction<uint8(const uint8 CurRow)>& StartColCalc)
{
	const auto GridOverlay = SNew(SOverlay);
	uint8 HexIndex = 0;

	for (uint8 CurRow = 0; CurRow < NumRows; CurRow++)
	{
		const auto CurRowLength = GetNumHexesInRow(CurRow);
		uint8 CurActualCol = StartColCalc(CurRow); //Starts as first index in row
		for (uint8 CurCol = 0; CurCol < CurRowLength; CurCol++) //Hexes in current row
		{
			AddSlotToGridOverlay(GridOverlay, HexIndex, CurActualCol, CurRow);
			CurActualCol += 2;
			HexIndex++;
		}
	}

	ChildSlot
	[
		GridOverlay
	];
}

const FButtonStyle& SHexGridSelectionWidget::GetHexButtonStyle(const uint8 Index) const
{
	static const FString FolderPath = TEXT("/Game/EditorScripts/BuildingEditor/");

	static const auto CenterHexagonSprite = Cast<UTexture2D>(
		StaticLoadObject(UTexture2D::StaticClass(), nullptr, *(FolderPath + TEXT("HexButtonCenter.HexButtonCenter"))));
	static const auto EmptyHexagonSprite = Cast<UTexture2D>(
		StaticLoadObject(UTexture2D::StaticClass(), nullptr, *(FolderPath + TEXT("HexButton.HexButton"))));
	static const auto TileHexagonSprite = Cast<UTexture2D>(
		StaticLoadObject(UTexture2D::StaticClass(), nullptr, *(FolderPath + TEXT("HexButtonTile.HexButtonTile"))));

	static const auto CenterHexagonBrush = FSlateImageBrush(CenterHexagonSprite, FVector2D(HexWidth, HexHeight));
	static const auto EmptyHexagonBrush = FSlateImageBrush(EmptyHexagonSprite, FVector2D(HexWidth, HexHeight));
	static const auto TileHexagonBrush = FSlateImageBrush(TileHexagonSprite, FVector2D(HexWidth, HexHeight));

	static const auto CenterHexagonButtonStyle = FButtonStyle()
	                                             .SetNormal(CenterHexagonBrush)
	                                             .SetHovered(CenterHexagonBrush)
	                                             .SetPressed(CenterHexagonBrush);
	static const auto EmptyHexagonButtonStyle = FButtonStyle()
	                                            .SetNormal(EmptyHexagonBrush)
	                                            .SetHovered(EmptyHexagonBrush)
	                                            .SetPressed(EmptyHexagonBrush);
	static const auto TileHexagonButtonStyle = FButtonStyle()
	                                           .SetNormal(TileHexagonBrush)
	                                           .SetHovered(TileHexagonBrush)
	                                           .SetPressed(TileHexagonBrush);

	if (Index == CenterIndex) return CenterHexagonButtonStyle;
	return GridData[Index] ? TileHexagonButtonStyle : EmptyHexagonButtonStyle;
}

FReply SHexGridSelectionWidget::OnClicked(const uint8 HexIndex)
{
	if (HexIndex != SelectedIndex)
	{
		OnTileSelectionChanged.Execute(&GridData[HexIndex], HexIndex == CenterIndex);
		SelectedIndex = HexIndex;
	}
	return FReply::Handled();
}

TArray<uint8> SHexGridSelectionWidget::GetNeighborIndices(const uint8 HexIndex) const
{
	return GetNeighborIndicesFunction(HexIndex);
}

TArray<uint8> SHexGridSelectionWidget::GetNeighborIndicesHex(const uint8 HexIndex, const uint8 NumRows, const uint8 CornerRowIndex) const
{
	TArray<uint8> NeighborIndices;

	const auto TileCoordinates = CoordinatesFromIndex(HexIndex);
	const auto ColIndex = TileCoordinates.X;
	const auto RowIndex = TileCoordinates.Y;

	const auto TilesInCurrentRow = GetNumHexesInRow(RowIndex);

	const auto IsRightMost = ColIndex == TilesInCurrentRow - 1;
	const auto IsLeftMost = ColIndex == 0;
	const auto IsFirstRow = RowIndex == 0;
	const auto IsLastRow = RowIndex == NumRows - 1;

	const auto IsUpperHalf = RowIndex <= CornerRowIndex;
	const auto IsLowerHalf = RowIndex >= CornerRowIndex;
	const auto IsTopRightEdge = IsRightMost && IsUpperHalf;
	const auto IsBottomRightEdge = IsRightMost && IsLowerHalf;
	const auto IsBottomLeftEdge = IsLeftMost && IsLowerHalf;
	const auto IsTopLeftEdge = IsLeftMost && IsUpperHalf;


	//TopRight
	NeighborIndices.Add(!IsFirstRow && !IsTopRightEdge
		                    ? HexIndex
		                    - TilesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    : MAX_uint8);
	//Right
	NeighborIndices.Add(!IsRightMost ? HexIndex + 1 : MAX_uint8);
	//BottomRight
	NeighborIndices.Add(!IsLastRow && !IsBottomRightEdge
		                    ? HexIndex
		                    + TilesInCurrentRow
		                    + (IsLowerHalf ? 0 : 1)
		                    : MAX_uint8);
	//BottomLeft
	NeighborIndices.Add(!IsLastRow && !IsBottomLeftEdge
		                    ? HexIndex
		                    - 1
		                    + TilesInCurrentRow
		                    + (IsLowerHalf ? 0 : 1)
		                    : MAX_uint8);
	//Left
	NeighborIndices.Add(!IsLeftMost ? HexIndex - 1 : MAX_uint8);
	//TopLeft
	NeighborIndices.Add(!IsFirstRow && !IsTopLeftEdge
		                    ? HexIndex
		                    - 1
		                    - TilesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    : MAX_uint8);

	return NeighborIndices;
}

TArray<uint8> SHexGridSelectionWidget::GetNeighborIndicesRDiag(const uint8 HexIndex) const
{
	TArray<uint8> NeighborIndices;

	const auto TileCoordinates = CoordinatesFromIndex(HexIndex);
	const auto TileCol = TileCoordinates.X;
	const auto TileRow = TileCoordinates.Y;

	const auto HexesInCurrentRow = GetNumHexesInRow(TileRow);

	const auto IsRightMost = TileCol == HexesInCurrentRow - 1;
	const auto IsLeftMost = TileCol == 0;
	const auto IsFirstRow = TileRow == 0;
	const auto IsLastRow = TileRow == 2 * Radius - 1;

	const auto IsTopRightEdge = IsRightMost && TileRow <= Radius - 1;
	const auto IsBottomRightEdge = IsRightMost && TileRow >= Radius - 1;
	const auto IsBottomLeftEdge = IsLeftMost && TileRow >= Radius;
	const auto IsTopLeftEdge = IsLeftMost && TileRow <= Radius;;
	const auto IsUpperHalf = TileRow <= Radius - 1;

	//TopRight
	NeighborIndices.Add(!IsFirstRow && !IsTopRightEdge
		                    ? HexIndex
		                    - HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    : MAX_uint8);
	//Right
	NeighborIndices.Add(!IsRightMost ? HexIndex + 1 : MAX_uint8);
	//BottomRight
	NeighborIndices.Add(!IsLastRow && !IsBottomRightEdge
		                    ? HexIndex
		                    + HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    : MAX_uint8);
	//BottomLeft
	NeighborIndices.Add(!IsLastRow && !IsBottomLeftEdge
		                    ? HexIndex
		                    - 1
		                    + HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    : MAX_uint8);
	//Left
	NeighborIndices.Add(!IsLeftMost ? HexIndex - 1 : MAX_uint8);
	//TopLeft
	NeighborIndices.Add(!IsFirstRow && !IsTopLeftEdge ? HexIndex - 1 - (HexesInCurrentRow - (IsUpperHalf ? 1 : 0)) : MAX_uint8);

	return NeighborIndices;
}

TArray<uint8> SHexGridSelectionWidget::GetNeighborIndicesLDiag(const uint8 HexIndex) const
{
	TArray<uint8> NeighborIndices;

	const auto TileCoordinates = CoordinatesFromIndex(HexIndex);
	const auto TileCol = TileCoordinates.X;
	const auto TileRow = TileCoordinates.Y;

	const auto HexesInCurrentRow = GetNumHexesInRow(TileRow);

	const auto IsRightMost = TileCol == HexesInCurrentRow - 1;
	const auto IsLeftMost = TileCol == 0;
	const auto IsFirstRow = TileRow == 0;
	const auto IsLastRow = TileRow == 2 * Radius - 1;

	const auto IsTopRightEdge = IsRightMost && TileRow <= Radius;
	const auto IsBottomRightEdge = IsRightMost && TileRow >= Radius;
	const auto IsBottomLeftEdge = IsLeftMost && TileRow >= Radius - 1;
	const auto IsTopLeftEdge = IsLeftMost && TileRow <= Radius - 1;
	const auto IsUpperHalf = TileRow <= Radius - 1;
	//View hexagon as two trapezoids stacked on top of each other. Easy to calculate their internal index-changes, but need special
	//behavior when shifting between the 2 in this case.
	const auto DownwardsShiftRow = Radius - 1;
	const auto UpwardsShiftRow = Radius;

	//TopRight
	NeighborIndices.Add(!IsFirstRow && !IsTopRightEdge
		                    ? HexIndex
		                    - HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    + (TileRow == UpwardsShiftRow ? 1 : 0)
		                    : MAX_uint8);
	//Right
	NeighborIndices.Add(!IsRightMost ? HexIndex + 1 : MAX_uint8);
	//BottomRight
	NeighborIndices.Add(!IsLastRow && !IsBottomRightEdge
		                    ? HexIndex
		                    + HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    - (TileRow == DownwardsShiftRow ? 1 : 0)
		                    : MAX_uint8);
	//BottomLeft
	NeighborIndices.Add(!IsLastRow && !IsBottomLeftEdge
		                    ? HexIndex
		                    - 1
		                    + HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    - (TileRow == DownwardsShiftRow ? 1 : 0)
		                    : MAX_uint8);
	//Left
	NeighborIndices.Add(!IsLeftMost ? HexIndex - 1 : MAX_uint8);
	//TopLeft
	NeighborIndices.Add(!IsFirstRow && !IsTopLeftEdge
		                    ? HexIndex
		                    - 1
		                    - HexesInCurrentRow
		                    + (IsUpperHalf ? 1 : 0)
		                    + (TileRow == UpwardsShiftRow ? 1 : 0)
		                    : MAX_uint8);

	return NeighborIndices;
}

//TODO Code for potential reuse
/*
EVisibility SSelectableHexGridWidget::GetHighlightVisibility(const uint8 Index) const
{
	const auto TileData = FBuildingDataEditorToolkit::GetTileData(Index);
	if (!TileData) return EVisibility::Collapsed;

	return EVisibility::Visible;
}
*/
