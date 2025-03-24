#pragma once
#include "Construction/Buildings/Building.h"

//TODO DEPRECATED

struct FCityGraphNode
{
	FCityGraphNode();

	TMap<ABuilding*, uint32> Distances;
	TMap<ABuilding*, TArray<FVector>> Paths; //TODO Use ATile*/FVector?
};

class FCityGraph
{
public:
	TMap<ABuilding*, FCityGraphNode> Nodes;

	void RecalculateDistances();
};
