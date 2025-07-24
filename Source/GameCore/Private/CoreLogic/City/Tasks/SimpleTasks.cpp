#include "CoreLogic/City/Tasks/SimpleTasks.h"

void UResourcePickupTask::Init(UStationaryResourceStorage* InStorage, UResourceRetrievalTicket* InRetrievalTicket)
{
	Storage = InStorage;
	RetrievalTicket = InRetrievalTicket;
}

void UResourceDropOffTask::Init(UStationaryResourceStorage* InStorage)
{
	Storage = InStorage;
}

void UWalkingTask::Init(const ATileGridInterface* InTargetTile)
{
	TargetTile = InTargetTile;
}

void UOrderTargetsTask::Init(const TArray<const ATileGridInterface*>& InTargetTiles)
{
	TargetTiles = InTargetTiles;
}