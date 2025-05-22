// Fill out your copyright notice in the Description page of Project Settings.


#include "PathfindingNode.h"

TArray<ATileGridInterface*> IPathfindingNode::GetPath(const IPathfindingNode* Target) const
{
	if(!RoutingTable.Contains(Target)) return {};
	return RoutingTable[Target];
}