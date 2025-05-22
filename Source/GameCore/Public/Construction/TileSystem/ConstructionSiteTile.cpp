#include "ConstructionSiteTile.h"

#include "EntryTile.h"
#include "RoadTile.h"

void AConstructionSiteTile::Init(const UTileData* TileData, ABuilding* InBuilding)
{
	ABuildingTile::Init(TileData, InBuilding);
	BuildingTileType = TileData->TileType;
}

bool AConstructionSiteTile::CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass,
                                       const ERelativePosition RelativePosition)
{
	return BuildingTileType == AEntryTile::StaticClass() && OtherTileClass == ARoadTile::StaticClass();
}
