// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/OutputTile.h"
#include "Construction/Util/ConstructionUtility.h"

AOutputTile::AOutputTile()
{
	OutputPosition = TopRight;
}

void AOutputTile::Init(const UTileData* TileData, const ERelativePosition InFacingDirection)
{
}

void AOutputTile::TakeResources(UResourceStorage ResourceAmountToFill) const //TODO Validate Retrieval Ticket?
{
	//ResourceAmountToFill += StoredResources;
}
