// Fill out your copyright notice in the Description page of Project Settings.

#include "TileGridInterface.h"

ATileGridInterface::ATileGridInterface()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
}

void ATileGridInterface::RemoveTileNeighbor(const ERelativePosition TilePosition)
{
	AdjacentTiles[TilePosition] = nullptr;
}

ATileGridInterface* ATileGridInterface::GetNeighbor(const uint8 RelativePosition) const
{
	return AdjacentTiles[RelativePosition];
}

ATileGridInterface* ATileGridInterface::GetNeighbor(const ERelativePosition RelativePosition) const
{
	return AdjacentTiles[StaticCast<int>(RelativePosition)];
}

TMap<ERelativePosition, ATileGridInterface*> ATileGridInterface::GetNeighbors() const
{
	auto Neighbors = TMap<ERelativePosition, ATileGridInterface*>();

	for (const auto RelativePosition : TEnumRange<ERelativePosition>())
	{
		auto Neighbor = AdjacentTiles[RelativePosition];
		if (!Neighbor) continue;
		Neighbors.Add(RelativePosition, Neighbor);
	}

	return Neighbors;
}

void ATileGridInterface::SetActive(const bool InActive)
{
	Active = InActive;
	if (!Active) return; //Don't propagate if set to false
	for (auto [_, Neighbor] : GetNeighbors()) {
		if (!Neighbor->Active) Neighbor->SetActive(true);
	}
}

void ATileGridInterface::ConnectToTile(ATileGridInterface* OtherTile, const ERelativePosition RelativePosition)
{
	//TODO Debug Log if overwriting Tile?
	AdjacentTiles[RelativePosition] = OtherTile;
	if (OtherTile->Active && !Active) SetActive(true);
	HandleConnectionLogic(OtherTile, RelativePosition);
}


