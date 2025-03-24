// Fill out your copyright notice in the Description page of Project Settings.
#include "Construction/TileSystem/InputTile.h"
#include "Construction/Util/ConstructionUtility.h"

AInputTile::AInputTile()
{
	InputPosition = TopRight;
}

void AInputTile::Init(const UTileSpecificInformation* TileSpecificInformation)
{
	InputPosition = Cast<UTileWithConnectionInformation>(TileSpecificInformation)->ConnectionPosition;
}

/**
 * @brief
 * Fills the InputTile with Resources from the given ResourceAmount and leaves excess resources in the given object
 * @param ResourceAmount Amount available to be given to this Tile
 */
void AInputTile::AddResources(FResourceAmount& ResourceAmount) const
{
	//StoredResources += ResourceAmount;
}
