#include "Construction/Buildings/ABuildingBase.h"

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	PrimaryActorTick.bCanEverTick = true;
}
