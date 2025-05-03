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

TArray<const ATile*> ABuildingTile::ResolvePath(const IPathfindingNode* TargetBuilding) const
{
	LOG_DEBUG("Trying to resolve path with connection-less BuildingTile")
	return {};
}

float ABuildingTile::GetTimeMultiplier()
{
	return Building->GetSpeedOfTime();
}
