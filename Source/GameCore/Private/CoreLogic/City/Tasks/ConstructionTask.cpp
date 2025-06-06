// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTask.h"

USimpleTask* UConstructionTask::GetNextTask()
{
	return Tasks.Pop();
}

void UConstructionTask::Init(UResourcePackage* InCost, const uint32 InNumWorkTicksRequired)
{
	Cost = InCost;
	NumWorkTicksRequired = InNumWorkTicksRequired;

	//Fill Tasks
}
