// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/Buildings/Building.h"

#include "BuildingAssets/BuildingData.h"
#include "CoreLogic/Villagers/Villager.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/TileSystem/RoadTile.h"
#include "Components/StaticMeshComponent.h"
#include "CommonUtil/CustomLogs.h"

ABuilding::ABuilding()
{
	OwnTiles = TArray<ABuildingTile*>();
	Active = false;
	RootComponent = CreateDefaultSubobject<UStaticMeshComponent>("RootComponent");
	PrimaryActorTick.bCanEverTick = false;
}

void ABuilding::Init(const TArray<ABuildingTile*>& BuildingTileArray, UCity* InCorrespondingCity, UStaticMesh* StaticMesh)
{
	OwnTiles = BuildingTileArray; //TODO Init other properties
	RegisterTiles();
	TotalVillagerSpace = 0;
	CorrespondingCity = InCorrespondingCity;

	if (const auto StaticMeshRoot = Cast<UStaticMeshComponent>(RootComponent))
	{
		StaticMeshRoot->SetStaticMesh(StaticMesh);
		StaticMeshRoot->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	}

	PrimaryActorTick.bCanEverTick = true;
	Active = true;
}

UUIData* ABuilding::GetInfo()
{
	const auto BuildingInfo = NewObject<UBuildingInfo>();
	BuildingInfo->Name = "Unknown Building";
	BuildingInfo->Description = "No Description provided";
	BuildingInfo->BindDelegates(this, {"Destroy"});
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
	for (const auto Tile : OwnTiles)
	{
		checkf(Tile, TEXT("EmptyTile during Tile-Registration"))

		Tile->SetBuilding(this);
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

// Called every frame
void ABuilding::Tick(const float DeltaSeconds)
{
	AActor::Tick(DeltaSeconds);
}

UBuildingInfo::UBuildingInfo()
{
}
