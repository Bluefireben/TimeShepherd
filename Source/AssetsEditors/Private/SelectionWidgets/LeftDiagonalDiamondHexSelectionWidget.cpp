#include "SelectionWidgets/LeftDiagonalDiamondHexSelectionWidget.h"
#include "CommonUtil/CustomLogs.h"

void SLeftDiagonalDiamondHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesLDiag(HexIndex);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 SLeftDiagonalDiamondHexSelectionWidget::GetAmountOfHexes()
{
	uint8 NumHexes = 0;
	for (uint8 CurRadius = 1; CurRadius <= Radius; CurRadius++)
	{
		NumHexes += 4 + 6 * (CurRadius - 1); //Magic numbers but what can I do
	}
	return NumHexes;
}

void SLeftDiagonalDiamondHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(Radius * 2, [this](const uint8 CurRow)
	{
		//Difference between leftmost point (at index "Radius - 1") and RowIndex
		return FMath::Abs(Radius - 1 - CurRow);
	});
}

uint8 SLeftDiagonalDiamondHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if (BuildingData->Tiles.IsEmpty()) return 1;
	FVector2D CenterPosition;
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::NorthEastEdge: CenterPosition = FVector2D(-0.25, -0.375);
		break;
	case EPositionInHex::SouthWestEdge: CenterPosition = FVector2D(0.25, 0.375);
		break;
	default: return 4; //For error return highest possible radius to avoid breaking BuildingData
	}
	return GetMinimumRadiusCommon(BuildingData, CenterPosition, ESelectionGeometry::LeftDiagonalDiamond);
}

uint8 SLeftDiagonalDiamondHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	switch (CenterPositionType)
	{
	case EPositionInHex::NorthEastEdge: return IndexFromCoordinates(Radius - 1, Radius);
	case EPositionInHex::SouthWestEdge: return IndexFromCoordinates(Radius, Radius - 1);
	default: LOG(LogTemp, Warning, "Invalid CenterPositionType for LeftDiagonalDiamondSelectionWidget: %d", CenterPositionType)
	}
	return 0;
}

uint8 SLeftDiagonalDiamondHexSelectionWidget::GetNumHexesInRow(const uint8 Row) const
{
	return Row < Radius ? Radius + 1 + Row : 2 * Radius - (Row - Radius);
}
