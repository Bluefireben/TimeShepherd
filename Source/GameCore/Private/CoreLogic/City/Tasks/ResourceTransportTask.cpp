// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ResourceTransportTask.h"

void UResourceTransportTask::Init(UResourcePackage* InResourcesRequested, ITaskBuilding* InTarget, const uint8 InPriority)
{
	ResourcesRequested = InResourcesRequested;
	Target = InTarget;
	Priority = InPriority;
}

void UResourceTransportTask::SetPriority(const uint8 InPriority)
{
	Priority = InPriority;
}
