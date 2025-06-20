// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/TaskBase.h"

void UTaskBase::InitBase(const uint8 NumberOfWorkers, const TArray<TTuple<ITaskTarget*, ETaskActionType>>& InTaskTargets)
{
	TaskTargets = InTaskTargets;
}
