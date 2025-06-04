#include "CoreLogic/City/ResourceManagement/CityResourceManager.h"
#include "CommonUtil/CustomLogs.h"

void FCityResourceManager::RegisterBuilding(const AWorkBuilding* NewWorkBuilding)
{
	const auto TurnOver = NewWorkBuilding->GetResourceThroughput();

	for (auto [ResourceType, Amount] : TurnOver)
	{
		if (!ResourceGraphs.Contains(ResourceType))
		{
			ResourceGraphs.Add(ResourceType, FResourceGraph(CreateGetPathLengthDelegate(), ResourceType));
		}
		ResourceGraphs[ResourceType].AddBuilding(NewWorkBuilding, Amount);
	}
	//Find Circuit
	//Add to Circuit
	//Bind to on change
}

void FCityResourceManager::UpdateBuilding(const AWorkBuilding* Building)
{
	const auto TurnOver = Building->GetResourceThroughput();

	for (auto [ResourceType, Amount] : TurnOver)
	{
		if (!ResourceGraphs.Contains(ResourceType))
		{
			ResourceGraphs.Add(ResourceType, FResourceGraph(CreateGetPathLengthDelegate(), ResourceType));
			ResourceGraphs[ResourceType].AddBuilding(Building, Amount);
		} else
		{
			ResourceGraphs[ResourceType].UpdateBuildingThroughput(Building, Amount);
		}
	}
}

void FCityResourceManager::RecalculateDistribution(const EResourceType ResourceType)
{
	for (auto [ProducerPointer, ConsumerPointer, Flow] : ResourceGraphs[ResourceType].CalculateMinCostFlow())
	{
		static_cast<AWorkBuilding*>(ProducerPointer); //TODO
		static_cast<AWorkBuilding*>(ConsumerPointer); //TODO
		LOG(LogTemp, Warning, "%p, %p, Flow: %d", ProducerPointer, ConsumerPointer, Flow)
	}

}

FCityResourceManager::FGetPathLengthDelegateType FCityResourceManager::CreateGetPathLengthDelegate()
{
	return [](const void* SourceBuilding, const void* TargetBuilding)
	{
		return static_cast<const AWorkBuilding*>(SourceBuilding)
			->GetPath(static_cast<const AWorkBuilding*>(TargetBuilding)).Num();
	};
}
