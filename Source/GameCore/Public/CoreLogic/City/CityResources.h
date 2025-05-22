#pragma once
#include "CoreLogic/Resources/ResourceStorages.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"

class ATileGridInterface;

class FCityResources final : FResourceStorageObserver
{
public:
	FCityResources();

	//FResourceStorageObserver Implementation
	virtual void AddResources(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual void AddResources(const FResourcePackage& ResourcePackage) override;
	virtual void RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual void RemoveResources(const FResourcePackage& ResourcePackage) override;

	void AddSource(FStationaryResourceStorage* Source);
	void RemoveSource(FStationaryResourceStorage* Source);
	bool CanAfford(const FResourcePackage& Cost) const;

	TArray<FResourceRetrievalTicket> RequestResources(ATileGridInterface* SourcePosition, FResourcePackage& RequiredAmount);
	/**
	 * @brief Does NOT check if [Cost] is affordable, should always be predecessed by a call to CanAfford()
	 */
	bool PayResources(const FResourcePackage& Cost); //TODO Rename properly and append other functions to cover all functionality

private:
	TArray<FStationaryResourceStorage*> Sources;
	FResourcePackage TotalResources;
};
