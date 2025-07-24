// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CoreLogic/City/Tasks/TaskUtils.h"
#include "UObject/Object.h"
#include "TaskWrapper.generated.h"

/**
 *
 */


UCLASS()
class GAMECORE_API UTaskWrapper : public UObject
{
	GENERATED_BODY()

public:
	virtual FTaskStatus GetTask() PURE_VIRTUAL(UTaskBase::GetNextTask(), return FTaskStatus();); //TODO const?
	virtual void CancelTask();
	virtual void TaskDone(); //TODO
	
	template<typename TaskClass, typename... Params>
	static TaskClass* MakeTask(UObject* Outer, Params&&... TaskParameters)
	{
		auto Task = NewObject<TaskClass>(Outer);
		Task->Init(Forward<Params>(TaskParameters)...);
		return Task;
	}
	
	FSimpleDelegate OnCancel;
	FSimpleDelegate OnTaskDone;
};