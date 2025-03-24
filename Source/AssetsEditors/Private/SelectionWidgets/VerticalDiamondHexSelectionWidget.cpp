#include "SelectionWidgets/VerticalDiamondHexSelectionWidget.h"
#include "CommonUtil/CustomLogs.h"

void SVerticalDiamondHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesHex(HexIndex, 2 * Radius + 1, Radius);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 SVerticalDiamondHexSelectionWidget::GetAmountOfHexes()
{
	uint8 NumHexes = 0;
	for (uint8 CurRadius = 1; CurRadius <= Radius; CurRadius++)
	{
		NumHexes += 4 + 6 * (CurRadius - 1); //Magic numbers but what can I do
	}
	return NumHexes;
}

void SVerticalDiamondHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(Radius * 2 + 1, [this](const uint8 CurRow)
	{
		return FMath::Abs(Radius - CurRow);
	});
}

uint8 SVerticalDiamondHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if (BuildingData->Tiles.IsEmpty()) return 1;
	FVector2D CenterPosition;
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::EastEdge: CenterPosition = FVector2D(-0.5, 0);
		break;
	case EPositionInHex::WestEdge: CenterPosition = FVector2D(0.5, 0);
		break;
	default: return 4; //For error return highest possible radius to avoid breaking BuildingData
	}
	return GetMinimumRadiusCommon(BuildingData, CenterPosition, ESelectionGeometry::VerticalDiamond);
}

uint8 SVerticalDiamondHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	switch (CenterPositionType)
	{
	case EPositionInHex::EastEdge: return IndexFromCoordinates(Radius - 1, Radius);
	case EPositionInHex::WestEdge: return IndexFromCoordinates(Radius, Radius);
	default: LOG(LogTemp, Warning, "Invalid CenterPositionType for VerticalDiamondSelectionWidget: %d", CenterPositionType)
	}
	return 0;
}

uint8 SVerticalDiamondHexSelectionWidget::GetNumHexesInRow(const uint8 RowIndex) const
{
	//Number of hexes in center row - distance to center row
	return 2 * Radius - FMath::Abs(Radius - RowIndex);
}
