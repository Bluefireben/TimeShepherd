#pragma once
#include "Construction/Buildings/WorkBuilding.h"
#include "Construction/Interfaces/Producer.h"
#include "Construction/Interfaces/Consumer.h"
#include "Resources/ResourceTypes.h"
#include <functional>
#include "ResourceGraph.h"

class FCityResourceManager
{
public:
	void RegisterBuilding(const AWorkBuilding* NewWorkBuilding);

private:
	typedef std::function<int32(const void*, const void*)> FGetPathLengthDelegateType;

	TMap<EResourceType, FResourceGraph> ResourceGraphs;

	void UpdateBuilding(const AWorkBuilding* Building);
	void RecalculateDistribution(const EResourceType ResourceType);

	//ONLY CALL WITH AWorkbuilding*!! Dumbed down for boost min-cost-flow
	static FGetPathLengthDelegateType CreateGetPathLengthDelegate();
};

