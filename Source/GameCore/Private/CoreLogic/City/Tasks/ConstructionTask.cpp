// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTask.h"
#include "CoreLogic/City/Tasks/TaskBuildingTask.h"


FTaskQueryResult UConstructionTask::GetNextTask()
{
	//Phase 1: Acquire resources
	if (!PendingResources->IsEmpty())
	{
		const auto ConstructionLocation = ConstructionSite->GetTaskTile();
		const auto BatchTickets = City->RequestResources(ConstructionLocation, PendingResources);
		const auto RetrievalTask = NewObject<UResourceRetrievalTask>();
		RetrievalTask->Init(ConstructionLocation, BatchTickets);
		RetrievalTask->OnCancel.BindLambda([this]{}); //TODO ReInsert resources how?
		return FTaskQueryResult::MakeFollowUp(RetrievalTask);
	}
	if (!ResourcesInTransit->IsEmpty()) //Wait for resources
	{
		return FTaskQueryResult::MakeWait(10); //TODO Wait duration
	}
	//Phase 2: Construct building
	if (CurWorkersOnSite < MaxNumWorkersOnSite) {
		CurWorkersOnSite++;
		const auto ConstructionTask = NewObject<UTaskBuildingTask>();
		ConstructionTask->Init(ConstructionSite);
		ConstructionTask->OnCancel.BindLambda([this]{CurWorkersOnSite--;});
		return FTaskQueryResult::MakeFollowUp(ConstructionTask);
	}
	
	return FTaskQueryResult::MakeWait(10); //Cancels when done anyway?, TODO Design
}

void UConstructionTask::CancelTask()
{
	for (const auto Subtask: ActiveSubtasks)
	{
		Subtask->CancelTask();
	}
}

void UConstructionTask::Init(const AConstructionSite* InConstructionSite, UResourcePackage* InCost, const uint8 InMaxNumWorkersOnSite, UCity* InCity)
{
	PendingResources = InCost;
	ResourcesInTransit = NewObject<UResourcePackage>(this);
	ConstructionSite = InConstructionSite;
	MaxNumWorkersOnSite = InMaxNumWorkersOnSite;
	City = InCity;
	
	//Fill Tasks
}
