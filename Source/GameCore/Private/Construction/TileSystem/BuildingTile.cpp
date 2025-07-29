// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/Buildings/Building.h"
#include "GameUtility/Public/CommonUtil/CustomLogs.h"

ABuildingTile::ABuildingTile()
{
}

void ABuildingTile::Init(const UTileData* TileData, const ERelativePosition InFacingDirection)
{
	FacingDirection = InFacingDirection;
}

TArray<const ATileGridInterface*> ABuildingTile::ResolvePath(const ATileGridInterface* TargetTile) const
{
	LOG_DEBUG("Trying to resolve path with connection-less BuildingTile")
	return {};
}

void ABuildingTile::SetActive(const bool InActive)
{
	Super::SetActive(InActive);
	//TODO Set Building -> Delegate
}
