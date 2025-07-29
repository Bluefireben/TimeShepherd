// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SimpleTasks.h"
#include "TaskWrapper.h"
#include "TaskUtils.h"
#include "CoreLogic/City/City.h"
#include "ConstructionTaskWrapper.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UConstructionTaskWrapper : public UTaskWrapper
{
	GENERATED_BODY()
public:
	void Init(const AConstructionSite* InConstructionSite, UResourcePackage* InCost, const uint8 InMaxNumWorkersOnSite, UCity* InCity);
	
	//FTaskUtils GetNextTaskDetails(); TODO for advanced decision-making
	virtual FTaskStatus GetTask() override;

private:
	UPROPERTY()
	UResourceGatheringTaskWrapper* ResourceGatheringTask;
	UPROPERTY()
	bool ResourceGatheringComplete;
	UPROPERTY()
	TArray<USimpleTask*> ActiveSubtasks;
	UPROPERTY()
	const AConstructionSite* ConstructionSite;
	
	uint32* NumWorkTicksRequired;
	UPROPERTY()
	uint8 NumAssignedWorkers;
	UPROPERTY()
	uint8 MaxNumWorkersOnSite;
	UPROPERTY()
	UResourcePackage* DeliveredResources;
	UPROPERTY()
	UCity* City;

	void OnResourceGatheringComplete();
	void RemoveAssignedWorker();
};
