#pragma once
#include "ResourceGraph.h"
#include "Construction/Buildings/WorkBuilding.h"
#include "Construction/Interfaces/Producer.h"
#include "Construction/Interfaces/Consumer.h"
#include "Resources/ResourceTypes.h"

class FCityResourceManager
{
public:
	void RegisterBuilding(const AWorkBuilding* NewWorkBuilding);

private:
	TMap<EResourceType, FResourceGraph> ResourceGraphs;

	void UpdateProducer(const UProducer* Producer); //TODO Bind to on-change event
	void UpdateConsumer(const UConsumer* Consumer);
};
