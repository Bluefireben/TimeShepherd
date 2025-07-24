// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTaskWrapper.h"
#include "CoreLogic/City/Tasks/TaskBuildingTask.h"


FTaskStatus UConstructionTaskWrapper::GetTask()
{
	//Phase 1: Acquire resources
	if (!ResourceGatheringComplete)
	{
		return ResourceGatheringTask->GetTask();
	}
	//Phase 2: Construct building
	if (CurWorkersOnSite < MaxNumWorkersOnSite) {
		CurWorkersOnSite++;
		const auto ConstructionTask = NewObject<UTaskBuildingTask>();
		ConstructionTask->Init(ConstructionSite);
		//ConstructionTask->OnCancel.BindLambda([this]{CurWorkersOnSite--;}); TODO BuildingTask?
		//return FTaskStatus::MakeFollowUp(ConstructionTask); TODO
	}
	
	return FTaskStatus::MakeWait(10); //Cancels when done anyway?, TODO Design
}

void UConstructionTaskWrapper::CancelTask()
{
	for (const auto Subtask: ActiveSubtasks)
	{
	}
}

void UConstructionTaskWrapper::Init(const AConstructionSite* InConstructionSite, UResourcePackage* InCost, const uint8 InMaxNumWorkersOnSite, UCity* InCity)
{
	ConstructionSite = InConstructionSite;
	MaxNumWorkersOnSite = InMaxNumWorkersOnSite;
	City = InCity;
	
	ResourceGatheringTask = NewObject<UResourceGatheringTaskWrapper>();
	ResourceGatheringTask->Init(ConstructionSite->GetResourceStorage(), InCost, City);
	ResourceGatheringTask->OnTaskDone.BindLambda([this]{ResourceGatheringComplete = true;
		City->SetTaskState(this, ENextTaskStep::Building);});
}
