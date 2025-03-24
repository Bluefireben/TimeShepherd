#include "SelectionWidgets/ReverseTriangleHexSelectionWidget.h"
#include "CommonUtil/CustomLogs.h"

void SReverseTriangleHexSelectionWidget::Construct(const FArguments& InArgs)
{
	GetNeighborIndicesFunction = [this](const uint8 HexIndex)
	{
		return GetNeighborIndicesHex(HexIndex, 2 * Radius, Radius - 1);
	};
	SHexGridSelectionWidget::Construct(InArgs);
}

uint8 SReverseTriangleHexSelectionWidget::GetAmountOfHexes()
{
	const auto Gauss = [](const uint8 N)
	{
		return N * (N + 1) / 2;
	};

	const uint8 TriangleN = 2 + (Radius - 1) * 3;
	const uint8 TriangleRestN = Radius - 1;
	return Gauss(TriangleN) - Gauss(TriangleRestN);
}

void SReverseTriangleHexSelectionWidget::DrawGrid()
{
	DrawGridInternal(Radius * 2, [this](const uint8 CurRow)
	{
		return FMath::Abs(Radius - 1 - CurRow);
	});
}

uint8 SReverseTriangleHexSelectionWidget::GetMinimumRadius(UBuildingData* BuildingData)
{
	if (BuildingData->Tiles.IsEmpty()) return 1;
	FVector2D CenterPosition;
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::SouthWestCorner: CenterPosition = FVector2D(0.5, 0.25);
		break;
	case EPositionInHex::NorthCorner: CenterPosition = FVector2D(0, -0.5);
		break;
	case EPositionInHex::SouthEastCorner: CenterPosition = FVector2D(-0.5, 0.25);
		break;
	default: return 4; //For error return highest possible radius to avoid breaking BuildingData
	}

	return GetMinimumRadiusCommon(BuildingData, CenterPosition, ESelectionGeometry::ReverseTriangle);
}

uint8 SReverseTriangleHexSelectionWidget::GetCenterIndex(const EPositionInHex CenterPositionType) const
{
	switch (CenterPositionType)
	{
	case EPositionInHex::NorthCorner: return IndexFromCoordinates(Radius - 1, Radius);
	case EPositionInHex::SouthEastCorner: return IndexFromCoordinates(Radius - 1, Radius - 1);
	case EPositionInHex::SouthWestCorner: return IndexFromCoordinates(Radius, Radius - 1);
	default: LOG(LogTemp, Warning, "Invalid CenterPositionType for ReverseTriangleSelectionWidget: %d", CenterPositionType)
	}
	return 0;
}

uint8 SReverseTriangleHexSelectionWidget::GetNumHexesInRow(const uint8 Row) const
{
	return 2 * Radius - FMath::Abs(Radius - 1 - Row); //Hexes in row with corners - distance to that row
}
