#include "Construction/TileSystem/WallTile.h"

bool AWallTile::CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, const ERelativePosition RelativePosition)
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

void AWallTile::HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition)
{
	unimplemented()
}

ETileType AWallTile::GetTileType() const
{
	return ETileType::Wall;
}
