// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "ResourceTransportTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UResourceTransportTask : public UTaskBase //TODO Make struct?
{
	GENERATED_BODY()
public:
	void Init(UResourcePackage* InResourcesRequested, ITaskTarget* InTarget, const uint8 InPriority);
	void SetPriority(const uint8 InPriority); //TODO Parent class / Interface

	UPROPERTY()
	UResourcePackage* ResourcesRequested;
	ITaskTarget* Target;
	uint8 Priority;
};
