// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "TaskBuilding.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UTaskBuilding : public UInterface
{
	GENERATED_BODY()
};

/**
 *
 */
class GAMECORE_API ITaskBuilding
{
	GENERATED_BODY() //TODO on forward declare villager and task?

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	
	virtual void WorkOnTask(class AVillager* Villager, class UTaskWrapper* Task) PURE_VIRTUAL(ITaskBuilding::WorkOnTask());
	virtual const class ATileGridInterface* GetTaskTile() const PURE_VIRTUAL(ITaskBuilding::GetTaskTile(), return nullptr;);
};
