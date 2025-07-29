#pragma once
#include "TaskWrapper.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "SimpleTasks.generated.h"

enum class ESimpleTaskType
{
	ResourcePickup,
	ResourceDropOff,
	Walk,
	
};

UCLASS()
class USimpleTask : public UObject
{
	GENERATED_BODY()
};

UCLASS()
class UResourcePickupTask : public USimpleTask
{
	GENERATED_BODY()
public: //TODO Struct?
	void Init(UStationaryResourceStorage* InStorage, UResourceRetrievalTicket* InRetrievalTicket);

	UPROPERTY()
	UStationaryResourceStorage* Storage;
	UPROPERTY()
	UResourceRetrievalTicket* RetrievalTicket;
};

UCLASS()
class UResourceDropOffTask : public USimpleTask
{
	GENERATED_BODY()
	public:
	void Init(UStationaryResourceStorage* InStorage);
	UPROPERTY()
	UStationaryResourceStorage* Storage;
};

UCLASS()
class UWalkingTask : public USimpleTask
{
	GENERATED_BODY()
public:
	void Init(const ATileGridInterface* InTargetTile);

	UPROPERTY()
	const ATileGridInterface* TargetTile;
};


UCLASS()
class UOrderTargetsTask : public USimpleTask
{
	GENERATED_BODY()
public:
	void Init(const TArray<const ATileGridInterface*>& InTargetTiles);

	UPROPERTY()
	TArray<const ATileGridInterface*> TargetTiles;
};