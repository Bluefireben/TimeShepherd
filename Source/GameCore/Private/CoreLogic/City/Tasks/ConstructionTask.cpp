// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ConstructionTask.h"

void UConstructionTask::Init(const FResourcePackage& InCost, const uint32 InNumWorkTicksRequired)
{
	Cost = InCost;
	NumWorkTicksRequired = InNumWorkTicksRequired;
}
