// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "TaskWrapper.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "ResourceGatheringTaskWrapper.generated.h"

/**
 *
 */
class ATileGridInterface;
class UCity;

UCLASS()
class GAMECORE_API UResourceGatheringTaskWrapper : public UTaskWrapper
{
	GENERATED_BODY()
public:
	void Init(UStationaryResourceStorage* InTargetStorage, UResourcePackage* InResourcesRequired, UCity* InCity);
	virtual FTaskStatus GetTask() override;

	UPROPERTY()
	UCity* City;
	UPROPERTY()
	UStationaryResourceStorage* TargetStorage;
	UPROPERTY()
	UResourcePackage* PendingResources;
	UPROPERTY()
	UResourcePackage* ResourcesInTransit; //TODO Convert to some sort of map, RetrievalTicket to estimated time or sth
};

UCLASS()
class GAMECORE_API UResourceGatheringTask : public UMultiTargetTask
{
	GENERATED_BODY()
public:
	void Init(UStationaryResourceStorage* InTargetStorage, const TArray<UResourceRetrievalTicket*>& InRetrievalTickets);
	virtual USimpleTask* GetNextStep() override;
	
	UPROPERTY()
	UStationaryResourceStorage* TargetStorage;
	UPROPERTY()
	TMap<const ATileGridInterface*, UResourceRetrievalTicket*> RetrievalTicketLocations;
};