// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SimpleTask.h"
#include "TaskTarget.h"
#include "UObject/Object.h"
#include "TaskBase.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UTaskBase : public UObject
{
	GENERATED_BODY()

	//TODO const?
	virtual USimpleTask* GetNextTask() PURE_VIRTUAL(UTaskBase::GetNextTask(), return nullptr;);
	void InitBase(const uint8 NumberOfWorkers, const TArray<ITaskTarget*>& InTaskTargets);

protected:
	UPROPERTY()
	TArray<AVillager*> AssignedVillagers;

	UPROPERTY()
	uint8 OpenSlots;

	UPROPERTY()
	TArray<ITaskTarget*> TaskTargets;
};
