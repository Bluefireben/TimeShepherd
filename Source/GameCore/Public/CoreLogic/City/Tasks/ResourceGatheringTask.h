// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "ResourceGatheringTask.generated.h"

/**
 *
 */
class ATileGridInterface;
class UCity;

UCLASS()
class GAMECORE_API UResourceGatheringTask : public UTaskBase
{
	GENERATED_BODY()
public:
	void Init(const ATileGridInterface* InTargetTile, UResourcePackage* InResourcesRequired, UCity* InCity);
	virtual FTaskStatus NextStep() override;

	UPROPERTY()
	UCity* City;
	UPROPERTY()
	const ATileGridInterface* TargetTile;
	UPROPERTY()
	UResourcePackage* PendingResources;
	UPROPERTY()
	UResourcePackage* ResourcesInTransit; //TODO Convert to some sort of map, RetrievalTicket to estimated time or sth
};
