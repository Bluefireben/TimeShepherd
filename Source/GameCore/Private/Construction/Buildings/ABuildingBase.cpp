#include "Construction/Buildings/ABuildingBase.h"

ABuildingBase::ABuildingBase()
{//TODO Kys
	SelectionComponent = NewObject<USelectionComponent>(this, "SelectionComponent");
	SelectionComponent->RegisterComponent();
}
