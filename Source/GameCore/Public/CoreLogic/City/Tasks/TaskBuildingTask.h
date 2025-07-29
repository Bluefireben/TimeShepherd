#pragma once
#include "TaskBase.h"
#include "Construction/Buildings/ConstructionSite.h"
#include "TaskBuildingTask.generated.h"

UCLASS()
class UTaskBuildingTask : public UTaskBase //TODO Implement
{
	GENERATED_BODY()
public:
	
	void Init(const ITaskBuilding* InTaskBuilding);

	const ITaskBuilding* TaskBuilding;
};
