// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "Resources/ResourceAmount.h"
#include "ResourceRetrievalTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UResourceRetrievalTask : public UTaskBase
{
	GENERATED_BODY()
public:
	void Init(UResourcePackage* ResourcesToBeRetrieved, ITaskTarget* DeliveryTarget, const uint8 Priority);

	UResourceRetrievalTask* MakeBatch(UResourcePackage* ResourceBatch);
};
