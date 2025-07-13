#include "CoreLogic/City/Tasks/SimpleTasks.h"

void UResourceGatheringSimpleTask::Init(const ATileGridInterface* InTargetTile,
	const TArray<UResourceRetrievalTicket*>& InRetrievalTickets)
{
	TargetTile = InTargetTile;
	RetrievalTickets = InRetrievalTickets;
}
