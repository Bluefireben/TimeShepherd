#pragma once
#include "Resources/ResourceTypes.h"

class ATileGridInterface;
struct FResourcePackage;
struct FResourceStorage;
struct FStationaryResourceStorage;

struct GAMECORE_API FResourceRetrievalTicket
{
	FResourceRetrievalTicket(const ATileGridInterface* InStoragePosition, FResourcePackage InRetrievableAmount, FStationaryResourceStorage* InSource);

	const ATileGridInterface* StoragePosition;
	FResourcePackage& RemainingAmount;
	FStationaryResourceStorage* Source;

	void Retrieve(FResourceStorage& ContainerToFillInto) const; //TODO Validate at extraction point? (Same Storage, same tile etc.)
	void ReleaseResources() const;
	void DeleteResources() const;
	const ATileGridInterface* GetTargetTile() const;
};