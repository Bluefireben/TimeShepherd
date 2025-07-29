// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTaskWrapper.h"
#include "CoreLogic/City/Tasks/TaskBuildingTask.h"

void UConstructionTaskWrapper::Init(const AConstructionSite* InConstructionSite, UResourcePackage* InCost, const uint8 InMaxNumWorkersOnSite, UCity* InCity)
{
	ConstructionSite = InConstructionSite;
	NumAssignedWorkers = 0;
	MaxNumWorkersOnSite = InMaxNumWorkersOnSite;
	City = InCity;
	
	ResourceGatheringTask = NewObject<UResourceGatheringTaskWrapper>();
	ResourceGatheringTask->Init(ConstructionSite->GetResourceStorage(), InCost, City);
	ResourceGatheringTask->OnTaskDone.BindUObject(this, &UConstructionTaskWrapper::OnResourceGatheringComplete);
}


FTaskStatus UConstructionTaskWrapper::GetTask()
{
	//Phase 1: Acquire resources
	if (!ResourceGatheringComplete)
	{
		return ResourceGatheringTask->GetTask(); //TODO Block Task if all resources are en route
	}
	//Phase 2: Construct building
	if (NumAssignedWorkers < MaxNumWorkersOnSite) {
		NumAssignedWorkers++;
		if (NumAssignedWorkers == MaxNumWorkersOnSite)
		{
			//TODO Block Task
		}
		
		const auto ConstructionTask = NewObject<UTaskBuildingTask>();
		ConstructionTask->Init(ConstructionSite);
		ConstructionTask->OnCancel.BindUObject(this, &UConstructionTaskWrapper::RemoveAssignedWorker); //TODO BuildingTask?
		return FTaskStatus::MakeFollowUp(ConstructionTask);
	}
	
	return FTaskStatus::MakeWait(10); //Cancels when done anyway?, TODO Design
}

void UConstructionTaskWrapper::OnResourceGatheringComplete()
{
	ResourceGatheringComplete = true;
}

void UConstructionTaskWrapper::RemoveAssignedWorker()
{
	if (NumAssignedWorkers == MaxNumWorkersOnSite)
	{
		//TODO Unlock task
	}
	NumAssignedWorkers--;
}
