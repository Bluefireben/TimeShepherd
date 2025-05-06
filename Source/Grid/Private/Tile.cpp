// Fill out your copyright notice in the Description page of Project Settings.

#include "Tile.h"

ATile::ATile()
{
	AdjacentTiles = TStaticArray<ATile*, 6>();
	for (auto& Tile : AdjacentTiles)
	{
		Tile = nullptr;
	}
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
}

void ATile::ConnectToTile(ATile* OtherTile, const ERelativePosition RelativePosition)
{
	//TODO Debug Log if overwriting Tile?
	AdjacentTiles[RelativePosition] = OtherTile;
	OtherTile->AdjacentTiles[InvertPosition(RelativePosition)] = this;

	HandleConnectionLogic(OtherTile, RelativePosition);
	OtherTile->HandleConnectionLogic(this, InvertPosition(RelativePosition));
}

void ATile::RemoveTileNeighbor(const ATile* OtherTile) //Maybe use relative pos again?
{
	for (int8 x = 0; x < 4; x++)
	{
		if (AdjacentTiles[x] == OtherTile)
		{
			AdjacentTiles[x] = nullptr;
		}
	}
}

ATile* ATile::GetNeighbor(const uint8 RelativePosition) const
{
	return AdjacentTiles[RelativePosition];
}

ATile* ATile::GetNeighbor(const ERelativePosition RelativePosition) const
{
	return AdjacentTiles[StaticCast<int>(RelativePosition)];
}

TMap<ERelativePosition, ATile*> ATile::GetNeighbors() const
{
	auto Neighbors = TMap<ERelativePosition, ATile*>();

	for (int8 x = 0; x < 6; x++)
	{
		auto Neighbor = AdjacentTiles[x];
		if (!Neighbor) continue;
		Neighbors.Add(StaticCast<ERelativePosition>(x), Neighbor);
	}

	return Neighbors;
}

bool ATile::VerifyPath(TArray<ATile*> Path)
{
	if (Path.IsEmpty())
	{
		return true;
	}
	const auto NextTile = Path.Pop();
	for (const auto Tile : AdjacentTiles)
	{
		if (Tile == NextTile)
		{
			return NextTile->VerifyPath(Path);
		}
	}
	return false;
}

uint16 ATile::GetRealPathLength(TArray<ATile*> Path)
{
	const float TimeMultiplier = GetTimeMultiplier();
	if (Path.IsEmpty()) return 1 / TimeMultiplier;
	return 1 / TimeMultiplier + Path.Pop()->GetRealPathLength(Path);
}

void ATile::Flush(TArray<ATile*>& FlushedTiles)
{
	G = MAX_uint16;
	H = 0;
	FlushedTiles.Add(this);
	for (auto AdjacentTile : AdjacentTiles)
	{
		if (AdjacentTile && !FlushedTiles.Contains(AdjacentTile)) AdjacentTile->Flush(FlushedTiles);
	}
}

TArray<ATile*> ATile::FindPath(const ATile* Target)
{
	if (!PathfindingCache.Contains(Target))
	{
		//PathfindingCache[Target] = ACity::GetPath(this, Target);
	} //TODO GridUtility?
	return PathfindingCache[Target];
}
