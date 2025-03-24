#include "BuildingAssets/ConstructableData.h"
#include "CommonUtil/CustomLogs.h"

UConstructableData::UConstructableData()
{
	CenterPositionType = EPositionInHex::NorthCorner;
	Tiles = {CreateDefaultSubobject<UTileData>("CenterHexData")};
	LOG_DEBUG("CreatedTile: %p", Tiles[0])
}
