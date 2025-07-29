#include "Construction/Buildings/BuildingBase.h"

#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/TileSystem/EntryTile.h"
#include "DataStructures/ZipContainer.h"

FBuildingTiles::FBuildingTiles(const TArray<ABuildingTile*>& InBuildingTiles)
{
	BuildingTiles = InBuildingTiles;

	for (const auto BuildingTile : BuildingTiles)
	{
		if (BuildingTile->GetTileType() == ETileType::Entry)
		{
			EntryTile = BuildingTile;
			break;
		}
	}
}

ABuildingTile* FBuildingTiles::operator[](const uint8 Index) const
{
	return BuildingTiles[Index];
}

ABuildingTile*& FBuildingTiles::operator[](const uint8 Index)
{
	return BuildingTiles[Index];
}

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	TimeComponent = CreateDefaultSubobject<UTimeComponent>("TimeComponent");
	PrimaryActorTick.bCanEverTick = true;

	SelectionComponent->UIDataDelegate.BindLambda([this] {return GetInfoWithDebug();}); //Lambda for dynamic resolve
}

void ABuildingBase::InitBase(const FBuildingTiles& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity)
{
	Tiles = InTiles;
	Hexes = InHexes;
	City = InCity;
}

UUIData* ABuildingBase::GetInfoWithDebug() const
{
	UE_LOG(LogTemp, Warning, TEXT("GetInfoWithDebug"))
	for (const auto [Tile, Hex] : TZipContainer(Tiles, Hexes))
	{
		UE_LOG(LogTemp, Warning, TEXT("Debugging Tile at %s"), *Tile->GetActorLocation().ToString());
		UE_LOG(LogTemp, Warning, TEXT("Tile Hex at %s"), *Hex->GetActorLocation().ToString());
		for (const auto [NeighborPos, Neighbor] : Tile->GetNeighbors())
		{
			UE_LOG(LogTemp, Warning, TEXT("TileNeighbor at %d: %s"), NeighborPos, *Neighbor->GetActorLocation().ToString());
			UE_LOG(LogTemp, Warning, TEXT("NeighborClass: %s"), *Neighbor->GetClass()->GetName());
		}
	}

	return GetInfo();
}
