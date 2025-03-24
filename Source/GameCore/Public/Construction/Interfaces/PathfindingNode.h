// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PathfindingNode.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UPathfindingNode : public UInterface
{
	GENERATED_BODY()
};

class IPathfindingNode //TODO Deprecated ?
{
	GENERATED_BODY()

public:
	uint16 G;
	uint16 H;

	void Flush()
	{
		G = MAX_uint16;
		H = 0;
	}

	FORCEINLINE uint16 GetF() const { return G + H; }
};
