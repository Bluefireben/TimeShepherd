// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/TaskWrapper.h"

void UTaskWrapper::CancelTask()
{
	OnCancel.Execute();
}

void UTaskWrapper::TaskDone()
{
}
