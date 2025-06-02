#include "Construction/Buildings/BuildingBase.h"

#include "Construction/TileSystem/BuildingTile.h"

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	TimeComponent = CreateDefaultSubobject<UTimeComponent>("TimeComponent");
	PrimaryActorTick.bCanEverTick = true;

	SelectionComponent->UIDataDelegate.BindLambda([this] {return GetInfoWithDebug();}); //Lambda for dynamic resolve
}

void ABuildingBase::InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity)
{
	Tiles = InTiles;
	Hexes = InHexes;
	City = InCity;
}

UUIData* ABuildingBase::GetInfoWithDebug() const
{
	for (const auto Tile : Tiles)
	{
		UE_LOG(LogTemp, Warning, TEXT("Debugging Tile at %s"), *Tile->GetActorLocation().ToString());
		for (const auto [NeighborPos, Neighbor] : Tile->GetNeighbors())
		{
			UE_LOG(LogTemp, Warning, TEXT("TileNeighbor at %d: %s"), NeighborPos, *Neighbor->GetActorLocation().ToString());
			UE_LOG(LogTemp, Warning, TEXT("NeighborClass: %s"), *Neighbor->GetClass()->GetName());
		}
	}

	return GetInfo();
}
