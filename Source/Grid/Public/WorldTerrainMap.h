#pragma once
#include "GridHex.h"
#include "Enums/ConstructionEnums.h"

class GRID_API FWorldTerrainMap
{
public:
	static void GenerateMap();
	static ETerrainType GetTerrainType(const FIntVector2 Coordinates);

private:
	TMap<FIntVector2, AGridHex*> ClaimedGridSquares; //TODO For API replace with GUID? should avoid GridSquare dependency
	//TODO Convert to matrix?
	TMap<FIntVector2, ETerrainType> TerrainMap; //Maps TerrainSquare-Coordinates to TerrainTypes
};
