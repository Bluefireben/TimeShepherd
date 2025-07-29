#include "ConstructionSiteTile.h"

#include "EntryTile.h"
#include "RoadTile.h"

void AConstructionSiteTile::Init(const UTileData* TileData, const ERelativePosition InFacingDirection)
{
	ABuildingTile::Init(TileData, InFacingDirection);
	BuildingTileType = TileData->TileType;
}

bool AConstructionSiteTile::CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass,
                                       const ERelativePosition RelativePosition)
{
	return BuildingTileType == AEntryTile::StaticClass() && OtherTileClass == ARoadTile::StaticClass();
}
