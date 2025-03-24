#include "SelectionWidgets/HexagonHexSelectionWidget.h"

void SHexagonHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesHex(HexIndex, 2 * Radius - 1, Radius - 1);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 SHexagonHexSelectionWidget::GetAmountOfHexes()
{
	uint8 NumHexes = 0;
	for (uint8 CurRadius = 1; CurRadius < Radius + 1; CurRadius++)
	{
		NumHexes += CurRadius == 1 ? 1 : (CurRadius - 1) * 6;
	}
	return NumHexes;
}

void SHexagonHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(2 * Radius - 1, [this](const uint8 CurRow)
	{
		return FMath::Abs(Radius - 1 - CurRow);
	});
}

uint8 SHexagonHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if(BuildingData->Tiles.IsEmpty()) return 1;
	return GetMinimumRadiusCommon(BuildingData, FVector2D(0, 0), ESelectionGeometry::Hexagon);
}

uint8 SHexagonHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	return IndexFromCoordinates(Radius - 1, Radius - 1);
}

uint8 SHexagonHexSelectionWidget::GetNumHexesInRow(const uint8 Row) const
{
	//Hexes in center row - distance between center row and target row
	return (1 + 2 * (Radius - 1)) - FMath::Abs(Radius - 1 - Row);
}
