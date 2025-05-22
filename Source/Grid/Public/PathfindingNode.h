// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class ATileGridInterface;

class GRID_API IPathfindingNode
{
public:
	TArray<ATileGridInterface*> GetPath(const IPathfindingNode* Target) const;

protected:
	TMap<IPathfindingNode*, TArray<ATileGridInterface*>> RoutingTable; //Maps target to path
};
