// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/EntryTile.h"

#include "Construction/TileSystem/RoadTile.h"
#include "Construction/Util/ConstructionUtility.h"

void AEntryTile::Init(const UTileSpecificInformation* TileSpecificInformation)
{
	//TODO Check successful cast
	EntryPosition = Cast<UTileWithConnectionInformation>(TileSpecificInformation)->ConnectionPosition;
}

bool AEntryTile::CanConnect(const TSubclassOf<ATile> OtherTileClass, const ERelativePosition RelativePosition)
{
	return OtherTileClass == ARoadTile::StaticClass() && RelativePosition == EntryPosition;
}

void AEntryTile::AddNeighborPreview(const ERelativePosition RelativePosition)
{
}

void AEntryTile::HandleConnectionLogic(ATile* OtherTile, ERelativePosition RelativePosition)
{
	//TODO
}

TArray<const ATile*> AEntryTile::ResolvePath(const ABuildingBase* TargetBuilding) const
{
	return AdjacentTiles[EntryPosition]->ResolvePath(TargetBuilding);
}
