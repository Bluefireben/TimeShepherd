// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/SingleTargetTask.h"

USimpleTask* USingleTargetTask::GetNextTask()
{
	const auto TaskTarget = TaskTargets[0];
	return USimpleTask::MakeBasicTask(TaskTarget->GetTaskTile(), &OpenSlots, TaskTarget->GetTaskStartAndInterruptionDelegates());
}
