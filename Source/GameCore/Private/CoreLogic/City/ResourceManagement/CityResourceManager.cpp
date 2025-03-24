#include "CoreLogic/City/ResourceManagement/CityResourceManager.h"

void FCityResourceManager::RegisterBuilding(const AWorkBuilding* NewWorkBuilding)
{
	const auto TurnOver = NewWorkBuilding->GetResourceTurnover();


	for (auto [ResourceType, Amount] : TurnOver)
	{
		ResourceGraphs[ResourceType].WorkBuildings.Add(NewWorkBuilding, Amount);
	}
	//Find Circuit
	//Add to Circuit
	//Bind to on change
}
