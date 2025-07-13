// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTask.h"
#include "CoreLogic/City/Tasks/TaskBuildingTask.h"


FTaskStatus UConstructionTask::NextStep()
{
	//Phase 1: Acquire resources
	if (!ResourceGatheringComplete)
	{
		return ResourceGatheringTask->NextStep();
	}
	//Phase 2: Construct building
	if (CurWorkersOnSite < MaxNumWorkersOnSite) {
		CurWorkersOnSite++;
		const auto ConstructionTask = NewObject<UTaskBuildingTask>();
		ConstructionTask->Init(ConstructionSite);
		//ConstructionTask->OnCancel.BindLambda([this]{CurWorkersOnSite--;}); TODO BuildingTask?
		return FTaskStatus::MakeFollowUp(ConstructionTask);
	}
	
	return FTaskStatus::MakeWait(10); //Cancels when done anyway?, TODO Design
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
	ConstructionSite = InConstructionSite;
	MaxNumWorkersOnSite = InMaxNumWorkersOnSite;
	City = InCity;
	
	ResourceGatheringTask = NewObject<UResourceGatheringTask>();
	ResourceGatheringTask->Init(ConstructionSite->GetTaskTile(), InCost, City);
	ResourceGatheringTask->OnTaskDone.BindLambda([this]{ResourceGatheringComplete = true;});
}
