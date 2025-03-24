#include "SelectionWidgets/RightDiagonalDiamondHexSelectionWidget.h"
#include "CommonUtil/CustomLogs.h"

void SRightDiagonalDiamondHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesRDiag(HexIndex);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 SRightDiagonalDiamondHexSelectionWidget::GetAmountOfHexes()
{
	uint8 NumHexes = 0;
	for (uint8 CurRadius = 1; CurRadius <= Radius; CurRadius++)
	{
		NumHexes += 4 + 6 * (CurRadius - 1); //Magic numbers but what can I do
	}
	return NumHexes;
}

void SRightDiagonalDiamondHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(Radius * 2, [this](const uint8 CurRow)
	{
		//Difference between leftmost point (at index "Radius") and RowIndex
		return FMath::Abs(Radius - CurRow);
	});
}

uint8 SRightDiagonalDiamondHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if (BuildingData->Tiles.IsEmpty()) return 1;
	FVector2D CenterPosition;
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::SouthEastEdge: CenterPosition = FVector2D(-0.25, 0.375);
		break;
	case EPositionInHex::NorthWestEdge: CenterPosition = FVector2D(0.25, -0.375);
		break;
	default: return 4; //For error return highest possible radius to avoid breaking BuildingData
	}
	return GetMinimumRadiusCommon(BuildingData, CenterPosition, ESelectionGeometry::RightDiagonalDiamond);
}

uint8 SRightDiagonalDiamondHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	switch (CenterPositionType)
	{
	case EPositionInHex::SouthEastEdge: return IndexFromCoordinates(Radius - 1, Radius - 1);
	case EPositionInHex::NorthWestEdge: return IndexFromCoordinates(Radius, Radius);
	default: LOG(LogTemp, Warning, "Invalid CenterPositionType for RightDiagonalDiamondSelectionWidget: %d", CenterPositionType)
	}
	return 0;
}

uint8 SRightDiagonalDiamondHexSelectionWidget::GetNumHexesInRow(const uint8 Row) const
{
	return Row < Radius ? Radius + 1 + Row : 2 * Radius - (Row - Radius);
}
