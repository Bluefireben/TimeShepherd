#include "Construction/Buildings/TheLab.h"

#include "Construction/TileSystem/InputTile.h"

void ATheLab::RegisterTiles()
{
	Super::RegisterTiles();
	for (const auto Tile : OwnTiles)
	{
		if (Tile->GetTileType() == ETileType::Input)
		{
			RegisterInputTile(Cast<AInputTile>(Tile), 100);
			//TODO Figure out where to put weight constants, TileData, BuildingData, separate DataAsset, constants across all buildings?
		}
	}
}
