// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/TaskBase.h"

void UTaskBase::CancelTask()
{
	OnCancel.Execute();
}

void UTaskBase::TaskDone()
{
}
