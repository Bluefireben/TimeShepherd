#include "CoreLogic/City/City.h"
#include "Construction/ConstructionManager.h"
#include "Tile.h"
#include "CoreLogic/Villagers/Villager.h"


UCity::UCity()
{
	CityCouncil = FCouncil();
}

TTuple<FVillagerTask, TArray<ATile*>> UCity::GetTask(AVillager* Villager)
{
	TArray<FVillagerTask> RelevantTasks;
	for (auto [Key, Value] : Tasks)
	{
		if (Value != 0)
		{
			RelevantTasks.Add(Key);
		}
	}

	if (RelevantTasks.Num() == 0)
	{
		return {FVillagerTask(), TArray<ATile*>()}; //TODO Get Random path for idling
	}

	auto RoutingTable = BreadthFirstSearch(Villager->GetCurrentTile(), RelevantTasks, Villager->GetWeightCarried());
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
	Tasks[TaskToAssign]--;
	return {TaskToAssign, RoutingTable[TaskToAssign].Key};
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

void UCity::AddTask(const FVillagerTask& Task)
{
	Tasks.Add(Task, Task.AmountOfWorkersTotal);
}

void UCity::RemoveTask(const FVillagerTask& Task)
{
	Tasks.Remove(Task);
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

TMap<FVillagerTask, TTuple<TArray<ATile*>, uint32>> UCity::BreadthFirstSearch(ATile* StartTile, TArray<FVillagerTask> AvailableTasks, const uint16 Weight)
{
	auto RoutingTable = TMap<FVillagerTask, TTuple<TArray<ATile*>, uint32>>();
	TArray<ATile*> TargetTiles;
	for (auto Task : AvailableTasks)
	{
		TargetTiles.Add(Task.TaskTile);
	}

	TArray<ATile*> ProcessingHeap = {};
	ProcessingHeap.HeapPush(StartTile, [](const ATile& A, const ATile& B) { return A < B; });
	TArray<ATile*> ProcessedTiles;

	ATile* CurrentTile;
	while (!ProcessingHeap.IsEmpty())
	{
		ProcessingHeap.HeapPop(CurrentTile, [](const ATile& A, const ATile& B) { return A < B; });
		if (TargetTiles.Contains(CurrentTile))
		{
			TargetTiles.Remove(CurrentTile);
			auto Path = TArray<ATile*>();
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
			ProcessingHeap.HeapPush(Neighbor, [](const ATile& A, const ATile& B) { return A < B; });
		}

		ProcessedTiles.Add(CurrentTile);
	}

	return RoutingTable;
}
