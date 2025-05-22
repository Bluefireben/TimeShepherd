// Fill out your copyright notice in the Description page of Project Settings.

#include "CoreLogic/Villagers/VillagerTask.h"
#include "Construction/Buildings/WorkBuilding.h"

FVillagerTask::FVillagerTask()
{
	TaskType = ETaskType::Idle;

	SourceBuilding = nullptr;
	AmountOfWorkersTotal = 0;
	TotalTimeNeededInSeconds = 0;
	ProvidedTimeInSeconds = 0;
}

FVillagerTask::FVillagerTask(AWorkBuilding* InSourceBuilding, const ETaskType InTaskType, const uint8 InAmountOfWorkersNeeded,
                             const uint16 InTotalTimeNeededInSeconds)
{
	SourceBuilding = InSourceBuilding;
	TaskType = InTaskType;
	AmountOfWorkersTotal = InAmountOfWorkersNeeded;
	TotalTimeNeededInSeconds = InTotalTimeNeededInSeconds;

	ProvidedTimeInSeconds = 0;
}

uint8 FVillagerTask::GetPriority() const
{
	return SourceBuilding->GetPriority();
}

bool FVillagerTask::AddWorker(AVillager* NewWorker)
{
	if (!AmountOfWorkersTotal) return false;
	AmountOfWorkersTotal--;
	CurrentWorkers.Add(NewWorker);
	return true;
}

void FVillagerTask::RemoveWorker(AVillager* Worker)
{
	ensureMsgf(CurrentWorkers.Contains(Worker), TEXT("Worker to be removed is not assigned to task"));
	CurrentWorkers.Remove(Worker);
	AmountOfWorkersTotal--;
}

void FVillagerTask::OnFinish()
{
	for (auto Worker : CurrentWorkers)
	{
	}
}

float FVillagerTask::GetProgressInPercent() const
{
	if (!ProvidedTimeInSeconds) return 0;
	return ProvidedTimeInSeconds / TotalTimeNeededInSeconds;
}

uint16 FVillagerTask::GetEstimatedRemainingTimeInSeconds() const
{
	//return (TotalTimeNeededInSeconds - ProvidedTimeInSeconds) / CurrentWorkers.Num() / SourceBuilding->GetSpeedOfTime();
    return 0; //TODO
}

void FVillagerTask::Tick()
{
	ProvidedTimeInSeconds += CurrentWorkers.Num();
}
