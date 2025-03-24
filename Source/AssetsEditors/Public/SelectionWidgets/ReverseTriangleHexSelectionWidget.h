#pragma once
#include "HexGridSelectionWidget.h"

//HexGrid-Pattern in form of a downwards pointing triangle
class SReverseTriangleHexSelectionWidget final : public SHexGridSelectionWidget
{
public:
	virtual void Construct(const FArguments& InArgs) override;
	virtual uint8 GetAmountOfHexes() override;
	virtual void DrawGrid() override;
	static uint8 GetMinimumRadius(UBuildingData* BuildingData);

private:
	virtual uint8 GetCenterIndex(const EPositionInHex CenterPositionType) const override;
	virtual uint8 GetNumHexesInRow(const uint8 Row) const override;
};
