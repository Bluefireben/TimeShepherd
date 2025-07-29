#include "CoreLogic/City/City.h"
#include "Construction/ConstructionManager.h"
#include "TileGridInterface.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "CoreLogic/Villagers/Villager.h"


UCity::UCity()
{
	CityCouncil = FCouncil();
	CityResources = CreateDefaultSubobject<UCityResources>("CityResources");
}

void UCity::Init(AClockTower* ClockTower)
{
	CityClockTower = ClockTower;
	
	CityResources->Init(&RoadLevel);
}

void UCity::RegisterConstructionSite(const AConstructionSite* ConstructionSite) const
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

UTaskBase* UCity::GetTask(const ATileGridInterface* VillagerPosition)
{
	UTaskWrapper* SelectedTask = CalculateHighestPriorityTask(VillagerPosition);

	const auto TaskStatus = SelectedTask->GetTask();
	switch (TaskStatus.ResultType)
	{
	case ETaskResultType::TaskDone:
		break;
	case ETaskResultType::TaskWaiting:
		break;
	case ETaskResultType::TaskUnaffordable:
		LockedResources.Add(TaskStatus.Value.Get<const UResourcePackage*>());
		break;
	case ETaskResultType::FollowupTask:
		
		return TaskStatus.Value.Get<UTaskBase*>();
	}

	LockedResources.Empty();
	return nullptr;
}

void UCity::SetTaskState(const UTaskWrapper* TaskWrapper, const ENextTaskStep TaskStatus)
{
}

TArray<ATileGridInterface*> UCity::CalculatePath(const ATileGridInterface* PositionA,
                                                 const ATileGridInterface* PositionB) const
{
	return {};
}

void UCity::OnRemoveRoad(const ARoadTile* RoadTile)
{
	//TODO Increase performance as required

}

void UCity::SpawnVillager(const ATileGridInterface* TargetTile)
{
	auto Villager = GetWorld()->SpawnActor<AVillager>(AVillager::StaticClass(), TargetTile->GetActorLocation(), FRotator::ZeroRotator);
	Villager->Init(TargetTile, FVillagerSpawnParams()); //TODO Default spawn params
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

void UCity::AddTask(UTaskWrapper* Task)
{
	PendingTasks.Add(Task);
}

void UCity::CancelTask(UTaskWrapper* Task)
{
	PendingTasks.Remove(Task);
	Task->CancelTask();
}

uint16 UCity::GetPriorityValueOfTravelDistance(const float Distance)
{
	return log(Distance); //TODO find good function
}

float UCity::GetTooLateMultiplier(const uint16 Distance, const UTaskWrapper* TaskToBeDone) //TODO Convert all values to constants => easier tweaking
{
	const auto EstimatedRemainingTime = 0; //TODO Fix
	//TODO Add constant for seconds needed for travelling 1 unit
	return Distance > EstimatedRemainingTime ? 0 : EstimatedRemainingTime - Distance <= 60 ? 0.1 : 1;
}

UTaskWrapper* UCity::CalculateHighestPriorityTask(const ATileGridInterface* VillagerPosition)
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

TMap<UTaskWrapper*, TTuple<TArray<ATileGridInterface*>, uint32>> UCity::BreadthFirstSearch(ATileGridInterface* StartTile, TArray<UTaskWrapper*> AvailableTasks, const uint16 Weight)
{
	auto RoutingTable = TMap<UTaskWrapper*, TTuple<TArray<ATileGridInterface*>, uint32>>();
	TArray<ATileGridInterface*> TargetTiles;
	for (auto Task : AvailableTasks)
	{
		TargetTiles.Add(nullptr); //TODO Fix this stuff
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
