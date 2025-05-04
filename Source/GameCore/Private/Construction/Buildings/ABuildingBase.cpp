#include "Construction/Buildings/ABuildingBase.h"

ABuildingBase::ABuildingBase()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	SelectionComponent = CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	PrimaryActorTick.bCanEverTick = true;
}
