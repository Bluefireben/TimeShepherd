// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "SingleTargetTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API USingleTargetTask : public UTaskBase
{
	GENERATED_BODY()
public:
	virtual USimpleTask* GetNextTask() override;
};
