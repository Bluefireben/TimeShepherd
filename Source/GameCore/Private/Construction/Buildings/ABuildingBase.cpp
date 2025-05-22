#include "Construction/Buildings/ABuildingBase.h"

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	AffectedByTimeComponent = CreateDefaultSubobject<UTimeComponent>("AffectedByTimeComponent");
	PrimaryActorTick.bCanEverTick = true;
}

void ABuildingBase::InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity)
{
	Tiles = InTiles;
	Hexes = InHexes;
	City = InCity;
}
