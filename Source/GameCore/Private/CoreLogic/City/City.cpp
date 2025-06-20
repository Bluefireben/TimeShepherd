#include "CoreLogic/City/City.h"
#include "Construction/ConstructionManager.h"
#include "TileGridInterface.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "CoreLogic/City/Tasks/ResourceTransportTask.h"
#include "CoreLogic/Villagers/Villager.h"
#include "Editor/Experimental/EditorInteractiveToolsFramework/Public/Behaviors/2DViewportBehaviorTargets.h"
#include "Editor/Experimental/EditorInteractiveToolsFramework/Public/Behaviors/2DViewportBehaviorTargets.h"


UCity::UCity()
{
	CityCouncil = FCouncil();
}

void UCity::Init(AClockTower* ClockTower)
{
	CityClockTower = ClockTower;
}

void UCity::RegisterConstructionSite(const AConstructionSite* ConstructionSite)
{
	CityClockTower->RegisterTimeComponent(ConstructionSite->GetAffectedByTimeComponent(), ConstructionSite->GetHexes());
}

void UCity::RegisterBuilding(ABuildingBase* Building)
{
	CityClockTower->RegisterTimeComponent(Building->GetAffectedByTimeComponent(), Building->GetHexes());
	if (Building->IsA(AWorkBuilding::StaticClass())) CityResourceManager.RegisterBuilding(Cast<AWorkBuilding>(Building));

	CityBuildings.Add(Building);
}

void UCity::RegisterRoad(const ARoadTile* Road)
{
}

void UCity::DestroyBuilding(const ABuildingBase* Building)
{
	const_cast<ABuildingBase*>(Building)->Destroy(); //TODO Implement
}

TTuple<USimpleTask*, TArray<ATileGridInterface*>> UCity::GetTask(const ATileGridInterface* VillagerPosition)
{
	UTaskBase* SelectedTask = CalculateHighestPriorityTask(VillagerPosition);

	USimpleTask* ActualTask = nullptr;

	if (const auto ResourceTransportTask = Cast<UResourceTransportTask>(SelectedTask))
	{
		const auto RoadLevel = GetRoadLevel(); //TODO ROadLevel as member property
		auto RetrievalTickets = CityResources.TryReserveResourceChunk(
			ResourceTransportTask->ResourcesRequested, MaxWeightTable[RoadLevel], MinWeightTable[RoadLevel]);
		//TODO Nearest storage first
		const auto RetrievalTask = NewObject<USimpleTask>();

		const auto DeliveryTask = NewObject<UTaskBase>();
		//TODO Init and set followuptask
	}
	return {ActualTask, TArray<ATileGridInterface*>()};
}

void UCity::OnRemoveRoad(const ARoadTile* RoadTile)
{
	//TODO Increase performance as required

}

uint8 UCity::GetRoadLevel()
{
	return 0; //TODO Implement
}

void UCity::UpdateFaith(const AVillager* Villager, const uint32 NewAmount)
{
	TotalFaith -= VillagerFaith[Villager] - NewAmount;
	VillagerFaith[Villager] = NewAmount;
}

void UCity::IncreaseFrustration(const uint16 Amount)
{
	for (const auto Villager : Inhabitants)
	{
		Villager->IncreaseFrustration(Amount);
	}
}

void UCity::AddTask(UTaskBase* Task)
{
	PendingTasks.Add(Task);
}

void UCity::RemoveTask(UTaskBase* Task)
{
	PendingTasks.Remove(Task);
}

uint16 UCity::GetPriorityValueOfTravelDistance(const float Distance)
{
	return log(Distance); //TODO find good function
}

float UCity::GetTooLateMultiplier(const uint16 Distance, const FVillagerTask& TaskToBeDone) //TODO Convert all values to constants => easier tweaking
{
	const auto EstimatedRemainingTime = TaskToBeDone.GetEstimatedRemainingTimeInSeconds();
	//TODO Add constant for seconds needed for travelling 1 unit
	return Distance > EstimatedRemainingTime ? 0 : EstimatedRemainingTime - Distance <= 60 ? 0.1 : 1;
}

UTaskBase* UCity::CalculateHighestPriorityTask(const ATileGridInterface* VillagerPosition)
{

	/* TODO Salvage old code
	TMap<FVillagerTask, uint16> TaskPriorityMap;

	for (auto Task : RelevantTasks)
	{
		if (!RoutingTable.Contains(Task)) continue;
		auto CurrentPathTuple = RoutingTable[Task];
		auto Distance = CurrentPathTuple.Value;
		int8 Priority = (GetPriorityValueOfTravelDistance(Distance) + Task.GetPriority()) *
			GetTooLateMultiplier(Distance, Task);
		TaskPriorityMap.Add(Task, Priority);
	}
	TaskPriorityMap.ValueSort(TGreater<uint16>());

	auto TaskToAssign = TaskPriorityMap.Array()[0].Key; //TODO Find better way
	//Tasks[TaskToAssign]--; TODO
	return {TaskToAssign, RoutingTable[TaskToAssign].Key};
	*/
	return nullptr;
}

void UCity::UpdateTickBasedProperties()
{
	if (Inhabitants.IsEmpty())
	{
		LowestHappiness = 0;
		AvgHappiness = 0;
		VillagersWithLowestHappiness = {};
		return;
	}
	LowestHappiness = Inhabitants[0]->GetHappiness();
	uint32 HappinessSum = 0;

	for (const auto Villager : Inhabitants)
	{
		const auto CurHappiness = Villager->GetHappiness();
		if (CurHappiness < LowestHappiness)
		{
			LowestHappiness = CurHappiness;
			VillagersWithLowestHappiness = {Villager};
		}
		else if (CurHappiness == LowestHappiness)
		{
			VillagersWithLowestHappiness.Add(Villager);
		}
		HappinessSum += CurHappiness;
	}
	AvgHappiness = HappinessSum / Inhabitants.Num();
}

TMap<FVillagerTask, TTuple<TArray<ATileGridInterface*>, uint32>> UCity::BreadthFirstSearch(ATileGridInterface* StartTile, TArray<FVillagerTask> AvailableTasks, const uint16 Weight)
{
	auto RoutingTable = TMap<FVillagerTask, TTuple<TArray<ATileGridInterface*>, uint32>>();
	TArray<ATileGridInterface*> TargetTiles;
	for (auto Task : AvailableTasks)
	{
		TargetTiles.Add(Task.TaskTile);
	}

	TArray<ATileGridInterface*> ProcessingHeap = {};
	ProcessingHeap.HeapPush(StartTile, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });
	TArray<ATileGridInterface*> ProcessedTiles;

	/* TODO
	ATileGridInterface* CurrentTile;
	while (!ProcessingHeap.IsEmpty())
	{
		ProcessingHeap.HeapPop(CurrentTile, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });
		if (TargetTiles.Contains(CurrentTile))
		{
			TargetTiles.Remove(CurrentTile);
			auto Path = TArray<ATileGridInterface*>();
			CurrentTile->GetPath(Path),
				RoutingTable.Add(FVillagerTask(), {Path, CurrentTile->GetG()}); //TODO Map tiles to tasks
			if (TargetTiles.IsEmpty()) break;
		}

		for (auto [_, Neighbor] : CurrentTile->GetNeighbors())
		{
			if (ProcessedTiles.Contains(Neighbor)) continue;

			const auto NewNeighborG = CurrentTile->GetG() + CurrentTile->GetTraverseCost();
			if (ProcessingHeap.Contains(Neighbor))
			{
				if (Neighbor->GetG() <= NewNeighborG) continue;
				ProcessingHeap.Remove(Neighbor);
			}

			Neighbor->SetG(NewNeighborG);
			ProcessingHeap.HeapPush(Neighbor, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });
		}

		ProcessedTiles.Add(CurrentTile);
	}
	*/

	return RoutingTable;
}
