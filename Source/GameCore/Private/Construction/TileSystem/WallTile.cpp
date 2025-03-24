#include "Construction/TileSystem/WallTile.h"

bool AWallTile::CanConnect(const TSubclassOf<ATile> OtherTileClass, const ERelativePosition RelativePosition)
{
	return false;
}

void AWallTile::AddNeighborPreview(const ERelativePosition RelativePosition)
{
	unimplemented()
}

void AWallTile::RemoveNeighborPreview() const
{
	unimplemented()
}

void AWallTile::HandleConnectionLogic(ATile* OtherTile, ERelativePosition RelativePosition)
{
	unimplemented()
}

ETileType AWallTile::GetTileType() const
{
	return ETileType::Wall;
}
