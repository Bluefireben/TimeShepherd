// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ResourceGatheringTask.h"
#include "CoreLogic/City/City.h"
#include "CoreLogic/City/Tasks/SimpleTasks.h"

void UResourceGatheringTask::Init(
	const ATileGridInterface* InTargetTile, UResourcePackage* InResourcesRequired, UCity* InCity)
{
	TargetTile = InTargetTile;
	PendingResources = InResourcesRequired;
	City = InCity;
}

FTaskStatus UResourceGatheringTask::NextStep()
{
	if (!PendingResources->IsEmpty())
	{
		const auto BatchTickets = City->RequestResources(TargetTile, PendingResources);
		if (BatchTickets.IsEmpty()) return FTaskStatus::MakeUnaffordable(PendingResources);
		const auto RetrievalTask = NewObject<UResourceGatheringSimpleTask>();
		RetrievalTask->Init(TargetTile, BatchTickets);
		return FTaskStatus::MakeFollowUp(RetrievalTask);
	}
	if (!ResourcesInTransit->IsEmpty())
	{
		return FTaskStatus::MakeWait(10); //TODO Time
	}
	
	OnTaskDone.Execute();
	return FTaskStatus::MakeResourceGatheringComplete(PendingResources);
}
