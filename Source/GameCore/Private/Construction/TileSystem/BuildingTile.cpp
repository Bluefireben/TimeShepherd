// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/Buildings/Building.h"
#include "GameUtility/Public/CommonUtil/CustomLogs.h"

ABuildingTile::ABuildingTile()
{
}

void ABuildingTile::Init(const UTileData* TileData, ABuilding* InBuilding)
{
	Building = InBuilding;
}

TArray<const ATileGridInterface*> ABuildingTile::ResolvePath(const IPathfindingNode* TargetBuilding) const
{
	LOG_DEBUG("Trying to resolve path with connection-less BuildingTile")
	return {};
}

void ABuildingTile::SetActive(const bool InActive)
{
	Super::SetActive(InActive);
	Building->SetActive(InActive);
}
