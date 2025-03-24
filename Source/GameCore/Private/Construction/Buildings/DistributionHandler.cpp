#include "Construction/Buildings/DistributionHandler.h"

void FDistributionQueue::AssignItem()
{
	BuildingStashes[BuildingQueue[CurrentIndex]]++;
}

void FDistributionHandler::CalibrateDistribution(const TMap<AWorkBuilding*, TTuple<EResourceType, float>>& ReservedProduction)
{

	//TODO Implement
}

void FDistributionHandler::OnProduceItem(const EResourceType ResourceType)
{
	ResourceDistributionQueues[ResourceType].AssignItem();
}
