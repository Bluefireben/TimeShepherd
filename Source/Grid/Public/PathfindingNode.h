// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

class ATile;

class GRID_API IPathfindingNode
{
public:
	TArray<ATile*> GetPath(const IPathfindingNode* Target) const;

protected:
	TMap<IPathfindingNode*, TArray<ATile*>> RoutingTable; //Maps target to path
};
