// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SimpleTask.h"
#include "TaskBase.h"
#include "Resources/ResourceAmount.h"
#include "ConstructionTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UConstructionTask : public UTaskBase
{
	GENERATED_BODY()
public:
	void Init(const FResourcePackage& InCost, uint32 InNumWorkTicksRequired);

private:
	UPROPERTY()
	FResourcePackage Cost;

	UPROPERTY()
	uint32 NumWorkTicksRequired;
};
