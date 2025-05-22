#pragma once

class AWorkBuilding;
class ATileGridInterface;
enum class EResourceType;

struct FDistributionQueue
{
	//Order in which WorkBuildings are assigned produced items. Items not reserved are assigned to [this] pointer
	TArray<AWorkBuilding*> BuildingQueue;
	//Index of building that is going to receive the next produced item
	uint16 CurrentIndex;
	TMap<AWorkBuilding*, uint16*> BuildingStashes;

	void AssignItem();
};

class FDistributionHandler
{
public:
	//Item Turnover in units/minute
	TMap<EResourceType, uint32> ItemTurnover;
	//Handles order in which buildings are assigned produced resources
	TMap<EResourceType, FDistributionQueue> ResourceDistributionQueues;
	//Items reserved for buildings
	TMap<TTuple<AWorkBuilding*, EResourceType>, uint32> BuildingStashes;

	TMap<EResourceType, TArray<ATileGridInterface*>> RetrievalPaths; //Paths to retrieve required resources

	/// Sets up DistributionQueues based on reservations
	/// @param ReservedProduction Production reserved for other buildings in units/minute
	void CalibrateDistribution(const TMap<AWorkBuilding*, TTuple<EResourceType, float>>& ReservedProduction);
	//Internally distributes produced item
	void OnProduceItem(const EResourceType ResourceType);
};
