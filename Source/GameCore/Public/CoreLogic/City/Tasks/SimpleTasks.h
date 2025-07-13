#pragma once
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "SimpleTasks.generated.h"

UCLASS()
class USimpleTask : public UObject
{
	GENERATED_BODY()
};

UCLASS()
class UResourceGatheringSimpleTask : public USimpleTask
{
	GENERATED_BODY()
public: //TODO Struct?

	void Init(const ATileGridInterface* InTargetTile, const TArray<UResourceRetrievalTicket*>& InRetrievalTickets);

	UPROPERTY()
	const ATileGridInterface* TargetTile;
	UPROPERTY()
	TArray<UResourceRetrievalTicket*> RetrievalTickets;
};