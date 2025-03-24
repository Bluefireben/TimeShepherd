// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/OutputTile.h"
#include "Construction/Util/ConstructionUtility.h"

AOutputTile::AOutputTile()
{
	OutputPosition = TopRight;
}

void AOutputTile::Init(const UTileSpecificInformation* TileSpecificInformation)
{
	OutputPosition = Cast<UTileWithConnectionInformation>(TileSpecificInformation)->ConnectionPosition;
}

void AOutputTile::TakeResources(FResourceStorage ResourceAmountToFill) const //TODO Validate Retrieval Ticket?
{
	//ResourceAmountToFill += StoredResources;
}
