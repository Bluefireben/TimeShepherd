#pragma once
#include "CoreLogic/Resources/ResourceStorages.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "Tasks/ResourceGatheringTaskWrapper.h"

class ATileGridInterface;

class FCityResources final : FResourceStorageObserver
{
public:
	FCityResources();

	//FResourceStorageObserver Implementation
	virtual void AddResources(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual void AddResources(const UResourcePackage* ResourcePackage) override;
	virtual void RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual void RemoveResources(const UResourcePackage* ResourcePackage) override;

	void AddSource(UStationaryResourceStorage* Source);
	void RemoveSource(UStationaryResourceStorage* Source);
	bool CanAfford(const UResourcePackage& Cost) const;

	TArray<UResourceRetrievalTicket*> TryReserveResourceChunk(UResourcePackage* DesiredResources, const ATileGridInterface* TargetTile, const uint16 RoadLevel, const TArray<const UResourcePackage*>
	                                                          & LockedResources); //TODO Add ReturnOnCancel param?

	TArray<UResourceRetrievalTicket*> RequestResources(ATileGridInterface* SourcePosition, UResourcePackage* RequiredAmount);
	/**
	 * @brief Does NOT check if [Cost] is affordable, should always be predecessed by a call to CanAfford()
	 */
	bool PayResources(UResourcePackage* Cost); //TODO Rename properly and append other functions to cover all functionality

private:
	TArray<UStationaryResourceStorage*> Sources;
	UResourcePackage* TotalResources;

	TArray<uint32> MaxWeightTable = {
		10,
		20,
		30,
		40,
		50
	};

	TArray<uint32> MinWeightTable = {
		1,
		2,
		3,
		4,
		5
	};
};
