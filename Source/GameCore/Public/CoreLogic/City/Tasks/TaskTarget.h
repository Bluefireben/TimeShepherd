// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TileGridInterface.h"
#include "UObject/Interface.h"
#include "TaskTarget.generated.h"

DECLARE_DELEGATE_OneParam(FVillagerAction, class AVillager*)

// This class does not need to be modified.
UINTERFACE()
class UTaskTarget : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class GAMECORE_API ITaskTarget
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual TTuple<FVillagerAction, FVillagerAction> GetTaskStartAndInterruptionDelegates() const
	PURE_VIRTUAL(ITaskTarget::GetTaskStartAndInterruptionDelegates(), return {};);

	virtual ATileGridInterface* GetTaskTile() const PURE_VIRTUAL(ITaskTarget::GetTaskTile(), return nullptr;);
};
