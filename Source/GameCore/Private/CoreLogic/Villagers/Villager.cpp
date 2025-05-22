#include "CoreLogic/Villagers/Villager.h"

#include "GameFramework/FloatingPawnMovement.h"

AVillager::AVillager()
{
	CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
}

UUIData* AVillager::GetInfo()
{
	auto VillagerInfo = NewObject<UVillagerInfo>();
	return VillagerInfo;
}

void AVillager::ForceAssignTask(const FVillagerTask& Task, const TArray<ATileGridInterface*>& Path)
{
	CurrentTask.RemoveWorker(this);
	CurrentTask = Task;
}

void AVillager::TaskComplete()
{
	//TODO finish
	//City->GetTask(this);
}

void AVillager::IncreaseFrustration(const uint16 Amount)
{
	Frustration += Amount; //TODO Overflow
}

void AVillager::VerifyPath(ATileGridInterface* RemovedTile)
{
	//if (!CurrentPath.Contains(RemovedTile)) return;
	//TODO Refactor to check with CityGraph
	/*if (const auto NewPath = City->GetPath(CurrentTile, CurrentTask.TaskTile); !NewPath.IsEmpty()) //calculate new path
	{
		CurrentPath = NewPath;
		return;
	}
	*/
	//const auto TaskTuple = City->GetTask(this);
	//CurrentTask = TaskTuple.Key;
	//CurrentPath = TaskTuple.Value;
}

void AVillager::Tick(const float DeltaSeconds)
{
	if (IsSleeping)
	{
		//TODO Add rest
	}

	if (auto PawnComp = GetComponentByClass(UPawnMovementComponent::StaticClass()))
	{
		Cast<UPawnMovementComponent>(PawnComp)->AddInputVector(FVector(1, 0, 0));
	}
}


UVillagerInfo::UVillagerInfo()
{
}
