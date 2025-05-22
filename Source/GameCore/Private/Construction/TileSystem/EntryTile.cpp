// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/EntryTile.h"

#include "Construction/Buildings/Building.h"
#include "Construction/TileSystem/RoadTile.h"
#include "Construction/Util/ConstructionUtility.h"

void AEntryTile::Init(const UTileData* TileData, ABuilding* InBuilding)
{
	Super::Init(TileData, InBuilding);
	const auto ConnectionInformation = Cast<UConnectionInformation>(TileData->OptionalTileData[HasConnection]);
	EntryPosition = ConnectionInformation->ConnectionPosition + GetFacingDirection(); //TODO nullptr excp
}

bool AEntryTile::CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, const ERelativePosition RelativePosition)
{
	return OtherTileClass == ARoadTile::StaticClass() && RelativePosition == EntryPosition;
}

void AEntryTile::AddNeighborPreview(const ERelativePosition RelativePosition)
{
}

void AEntryTile::HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition)
{
	//TODO
}

TArray<const ATileGridInterface*> AEntryTile::ResolvePath(const IPathfindingNode* TargetBuilding) const
{
	return AdjacentTiles[EntryPosition]->ResolvePath(TargetBuilding);
}
