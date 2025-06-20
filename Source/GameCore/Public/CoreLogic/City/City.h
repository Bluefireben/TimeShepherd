#pragma once
#include "GameFramework/Actor.h"

#include "CoreLogic/Villagers/Job.h"
#include "CoreLogic/Villagers/VillagerTask.h"
#include "Resources/ResourceAmount.h"
#include "CityResources.h"
#include "Council.h"
#include "Construction/Buildings/Building.h"
#include "ResourceManagement/CityResourceManager.h"
#include "CoreLogic/City/Tasks/ResourceRetrievalTask.h"
#include "City.generated.h"

class UResourceRetrievalTicket;
class UConstructionManager;
class AClockTower;
class ATileGridInterface;
class AVillager;
class AConstructionSite;



UCLASS(Blueprintable)
class GAMECORE_API UCity final : public UObject
{
	GENERATED_BODY()
	//TODO Maybe store the GridSquares/Tiles relevant to the city in here to accelerate Construction => simply move around index to find topLeft, BuildingSquares etc
	//Depends on the implementation of the procedural generation
public:
	UCity();
	void Init(AClockTower* ClockTower);

	void RegisterConstructionSite(const AConstructionSite* ConstructionSite);
	void RegisterBuilding(ABuildingBase* Building);
	void RegisterRoad(const ARoadTile* Road);
	void DestroyBuilding(const ABuildingBase* Building);

	//Tasks

	void AddTask(UTaskBase* Task);
	void RemoveTask(UTaskBase* Task);


	//Modify City Properties

	FORCEINLINE uint16 GetAmountOfInhabitants() const { return Inhabitants.Num(); }
	FORCEINLINE void AddResourceStorage(UStationaryResourceStorage* NewStorage) { CityResources.AddSource(NewStorage); }
	FORCEINLINE void RemoveResourceStorage(UStationaryResourceStorage* OldStorage) { CityResources.AddSource(OldStorage); }

	void UpdateFaith(const AVillager* Villager, uint32 NewAmount);
	void IncreaseFrustration(const uint16 Amount);

	//Resource Management
	bool CanAfford(const UResourcePackage& Cost) const { return CityResources.CanAfford(Cost); }
	TArray<UResourceRetrievalTicket*> RequestResources(ATileGridInterface* SourcePosition, UResourcePackage* RequiredAmount)
	{
		return CityResources.RequestResources(SourcePosition, RequiredAmount);
	}

	bool PayResources(UResourcePackage* Cost) { return CityResources.PayResources(Cost); }

	/**
	 * @brief Calculates the task with the highest priority
	 * @return A Tuple consisting of the task and the path leading to it from the given tile
	 */
	TTuple<USimpleTask*, TArray<ATileGridInterface*>> GetTask(const ATileGridInterface* VillagerPosition);

	void OnRemoveRoad(const ARoadTile* RoadTile);
	uint8 GetRoadLevel();

private:
	FCouncil CityCouncil;

	UPROPERTY()
	TArray<TObjectPtr<ATileGridInterface>> CityTiles;
	UPROPERTY()
	TArray<ABuildingBase*> CityBuildings;
	UPROPERTY()
	TArray<UTaskBase*> PendingTasks;
	UPROPERTY()
	TArray<UResourceRetrievalTask*> PendingResourceRetrievalTasks;

	UPROPERTY()
	TArray<AVillager*> Inhabitants;
	FCityResources CityResources;
	FCityResourceManager CityResourceManager;

	UPROPERTY()
	TObjectPtr<AClockTower> CityClockTower;
	UPROPERTY()
	TObjectPtr<AClockTower> PrimaryClockTower;

	//Stat Display Properties
	UPROPERTY()
	TMap<AVillager*, uint32> VillagerFaith;
	UPROPERTY()
	uint32 TotalFaith;
	TArray<TMap<AVillager*, uint32>> VillagerFanaticism; //TODO Use index or Map of Map? Custom DataStructure? <- prob this
	TTuple<uint32, uint32, uint32> TotalFanaticismValues;

	//Change-based-update Properties
	TMap<FJob, uint16> JobDistribution;

	//Tick-based-update Properties
	const float TimeBetweenPropertyUpdates = 1;
	float RemainingTimeUntilNextPropertyUpdate = TimeBetweenPropertyUpdates;

	float AvgHappiness;
	uint16 LowestHappiness;
	TArray<AVillager*> VillagersWithLowestHappiness; //TODO if enough properties, refactor into external struct

	void UpdateTickBasedProperties(); //TODO Look into this

	/**
	 * @brief Calculates a "RoutingTable" for the given tasks
	 * @return A Map containing a matching of Tasks to their respective paths and pathlengths
	 */
	static TMap<FVillagerTask, TTuple<TArray<ATileGridInterface*>, uint32>> BreadthFirstSearch(ATileGridInterface* StartTile, TArray<FVillagerTask> AvailableTasks, const uint16 Weight);


	/**
	 * @return A priority value calculated based on the distance given
	 */
	static uint16 GetPriorityValueOfTravelDistance(const float Distance);

	/**
	 * @brief Calculates a multiplier used to avoid Villagers pathing to tasks that would be done by the time they arrive
	 * @return The "Too late multiplier": 0 if the task will probably be done by the time of arrival, 0.1 if the task is almost done, 1 otherwise
	 */
	static float GetTooLateMultiplier(const uint16 Distance, const FVillagerTask& TaskToBeDone);

	UTaskBase* CalculateHighestPriorityTask(const ATileGridInterface* VillagerPosition);

	TArray<uint32> MaxWeightTable = {
		10,
		20,
		30,
		40,
		50
	};

	TArray<uint32> MinWeightTable = {
		1,
		2,
		3,
		4,
		5
	};
};
