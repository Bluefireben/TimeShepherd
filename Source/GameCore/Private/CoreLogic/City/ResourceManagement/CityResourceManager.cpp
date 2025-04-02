#include "CoreLogic/City/ResourceManagement/CityResourceManager.h"

void FCityResourceManager::RegisterBuilding(const AWorkBuilding* NewWorkBuilding)
{
	const auto TurnOver = NewWorkBuilding->GetResourceTurnover();


	for (auto [ResourceType, Amount] : TurnOver)
	{
		if (Amount > 0)
		{
			ResourceGraphs[ResourceType].Producers.Add(NewWorkBuilding, Amount);
		} else
		{
			ResourceGraphs[ResourceType].Consumers.Add(NewWorkBuilding, Amount);
		}
	}
	//Find Circuit
	//Add to Circuit
	//Bind to on change
}
