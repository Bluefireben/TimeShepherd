#pragma once
#include "Resources/ResourceTypes.h"

class ATile;
struct FResourcePackage;
struct FResourceStorage;
struct FStationaryResourceStorage;

struct GAMECORE_API FResourceRetrievalTicket
{
	FResourceRetrievalTicket(const ATile* InStoragePosition, FResourcePackage InRetrievableAmount, FStationaryResourceStorage* InSource);

	const ATile* StoragePosition;
	FResourcePackage& RemainingAmount;
	FStationaryResourceStorage* Source;

	void Retrieve(FResourceStorage& ContainerToFillInto) const; //TODO Validate at extraction point? (Same Storage, same tile etc.)
	void ReleaseResources() const;
	void DeleteResources() const;
	const ATile* GetTargetTile() const;
};