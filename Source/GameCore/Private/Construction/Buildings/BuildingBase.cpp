#include "Construction/Buildings/BuildingBase.h"

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	TimeComponent = CreateDefaultSubobject<UTimeComponent>("TimeComponent");
	PrimaryActorTick.bCanEverTick = true;

	SelectionComponent->UIDataDelegate.BindLambda([this] {return GetInfo();}); //Lambda for dynamic resolve
}

void ABuildingBase::InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity)
{
	Tiles = InTiles;
	Hexes = InHexes;
	City = InCity;
}
