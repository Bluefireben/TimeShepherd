#include "SelectionWidgets/TriangleHexSelectionWidget.h"

#include "BuildingDataEditorToolkit.h"
#include "CommonUtil/CustomLogs.h"

void STriangleHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesHex(HexIndex, 2 * Radius, Radius);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 STriangleHexSelectionWidget::GetAmountOfHexes()
{
	const auto Gauss = [](const uint8 N)
	{
		return N * (N + 1) / 2;
	};

	const uint8 TriangleN = 2 + (Radius - 1) * 3;
	const uint8 TriangleRestN = Radius - 1;
	return Gauss(TriangleN) - Gauss(TriangleRestN);
}

void STriangleHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(Radius * 2, [this](const uint8 CurRow)
	{
		return FMath::Abs(Radius - CurRow);
	});
}

uint8 STriangleHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if (BuildingData->Tiles.IsEmpty()) return 1;
	FVector2D CenterPosition;
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::NorthEastCorner: CenterPosition = FVector2D(-0.5, -0.25);
		break;
	case EPositionInHex::SouthCorner: CenterPosition = FVector2D(0, 0.5);
		break;
	case EPositionInHex::NorthWestCorner: CenterPosition = FVector2D(0.5, -0.25);
		break;
	default: return 4; //For error return highest possible radius to avoid breaking BuildingData
	}

	return GetMinimumRadiusCommon(BuildingData, CenterPosition, ESelectionGeometry::Triangle);
}

uint8 STriangleHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	switch (CenterPositionType)
	{
	case EPositionInHex::NorthEastCorner: return IndexFromCoordinates(Radius - 1, Radius);
	case EPositionInHex::SouthCorner: return IndexFromCoordinates(Radius - 1, Radius - 1);
	case EPositionInHex::NorthWestCorner: return IndexFromCoordinates(Radius, Radius);
	default: LOG(LogTemp, Warning, "Invalid CenterPositionType for TriangleSelectionWidget: %d", CenterPositionType)
	}
	return 0;
}

uint8 STriangleHexSelectionWidget::GetNumHexesInRow(const uint8 Row) const
{
	return 2 * Radius - FMath::Abs(Radius - Row); //Hexes in row with corners - distance to that row
}
