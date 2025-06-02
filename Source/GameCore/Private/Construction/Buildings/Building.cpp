// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/Buildings/Building.h"

#include "BuildingAssets/BuildingData.h"
#include "CoreLogic/Villagers/Villager.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/TileSystem/RoadTile.h"
#include "Components/StaticMeshComponent.h"
#include "CommonUtil/CustomLogs.h"
#include "GameUI/UIInterfaces/WorkBuildingUIInterface.h"

ABuilding::ABuilding()
{
	Active = false;

	SelectionComponent->UIDataDelegate.BindUObject(this, &ABuilding::GetInfo);
}

void ABuilding::Init(UStaticMesh* StaticMesh)
{
	SelectionComponent->Init(StaticMesh);
	RegisterTiles();
	TotalVillagerSpace = 0;

	Active = true;
}

UUIData* ABuilding::GetInfo() const
{
	const auto BuildingInfo = NewObject<UWorkBuildingUIInterface>(); //TODO
	BuildingInfo->UIWindowType = EUIWindowType::Basic;
	BuildingInfo->Init(this);
	return BuildingInfo;
}

bool ABuilding::Enter(AVillager* Villager) //TODO Add space reservations, so no collisions occur
{
	if (TotalVillagerSpace - Villagers.Num() == 0) return false;
	Villagers.Push(Villager);
	return true;
}

void ABuilding::Exit(AVillager* Villager)
{
	Villagers.Remove(Villager);
}

void ABuilding::AddNeighbor(const ERelativePosition NeighborPosition, const ARoadTile* Neighbor)
{

}

// Called when the game starts or when spawned
void ABuilding::BeginPlay()
{
	Super::BeginPlay();
}

void ABuilding::RegisterTiles()
{
	for (const auto Tile : Tiles)
	{
		checkf(Tile, TEXT("EmptyTile during Tile-Registration"))

		switch (Tile->GetTileType())
		{
		case ETileType::Uninitialized: LOG(LogCycleConstruction, Warning, "Invalid TileType in RegisterTiles: %d",
		                                      ETileType::Uninitialized)
		case ETileType::Entry: break;
		case ETileType::Input: break;
		case ETileType::Output: break;
		case ETileType::Wall: break;
		case ETileType::Road: LOG(LogCycleConstruction, Warning, "Invalid TileType in RegisterTiles: %d", ETileType::Road)
		case ETileType::NotImplementedYet: LOG(LogCycleConstruction, Warning, "Invalid TileType in RegisterTiles: %d",
		                                       ETileType::NotImplementedYet)
		default: ;
		}
	}
}

void ABuilding::Destroy()
{
	//TODO Implement
}

void ABuilding::SetActive(const bool InActive)
{
	Active = InActive; //TODO?
}

// Called every frame
void ABuilding::Tick(const float DeltaSeconds)
{
	AActor::Tick(DeltaSeconds);
}

UBuildingInfo::UBuildingInfo()
{
	UIWindowType = EUIWindowType::Basic;
}
