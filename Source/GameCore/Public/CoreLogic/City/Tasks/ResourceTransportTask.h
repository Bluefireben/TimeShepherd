// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "TaskBuilding.h"
#include "Resources/ResourceAmount.h"
#include "ResourceTransportTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UResourceTransportTask : public UTaskBase
{
	GENERATED_BODY()
public:
	void Init(UResourcePackage* InResourcesRequested, ITaskBuilding* InTarget, const uint8 InPriority);
	void SetPriority(const uint8 InPriority); //TODO Parent class / Interface

	UPROPERTY()
	UResourcePackage* ResourcesRequested;
	ITaskBuilding* Target;
	uint8 Priority;
};
