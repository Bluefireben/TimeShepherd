// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "Resources/ResourceAmount.h"
#include "TaskUtils.h"
#include "CoreLogic/City/City.h"
#include "ConstructionTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UConstructionTask : public UTaskBase
{
	GENERATED_BODY()
public:
	//FTaskUtils GetNextTaskDetails();
	virtual FTaskQueryResult GetNextTask() override;
	virtual void CancelTask() override;
	void Init(const AConstructionSite* InConstructionSite, UResourcePackage* InCost, const uint8 InMaxNumWorkersOnSite, UCity* InCity);

private:
	UPROPERTY()
	TArray<UTaskBase*> ActiveSubtasks;
	UPROPERTY()
	UResourcePackage* PendingResources;
	UPROPERTY()
	UResourcePackage* ResourcesInTransit; //TODO Convert to some sort of map, RetrievalTicket to estimated time or sth
	UPROPERTY()
	const AConstructionSite* ConstructionSite;
	UPROPERTY()
	uint32 NumWorkTicksRequired;
	UPROPERTY()
	uint8 CurWorkersOnSite;
	UPROPERTY()
	uint8 MaxNumWorkersOnSite;
	UPROPERTY()
	UResourcePackage* DeliveredResources;
	UPROPERTY()
	UCity* City;
};
