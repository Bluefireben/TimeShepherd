#include "WorldTerrainMap.h"

void FWorldTerrainMap::GenerateMap()
{
	//TODO
}

ETerrainType FWorldTerrainMap::GetTerrainType(const FIntVector2 Coordinates)
{
	return ETerrainType::Grass; //TODO ReturnProxy
	//if(!TerrainMap.Contains(Coordinates)) UE_RETURN_LOG_WITH_DEFAULT(LogCycleError, ETerrainType::NotImplementedYet, TEXT("TerrainMap doesn't contain given coordinates"))
	//return TerrainMap[Coordinates];
}
