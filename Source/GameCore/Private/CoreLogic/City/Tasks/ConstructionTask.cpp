// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTask.h"

USimpleTask* UConstructionTask::GetNextTask()
{
	if ()

	return Tasks.Pop();
}

void UConstructionTask::Init(UResourcePackage* InCost, const uint32 InNumWorkTicksRequired)
{
	Cost = InCost;
	NumWorkTicksRequired = InNumWorkTicksRequired;

	auto Storage = TaskTargets[0];
	auto ConstructionSite = TaskTargets[1];
	//Fill Tasks
}
