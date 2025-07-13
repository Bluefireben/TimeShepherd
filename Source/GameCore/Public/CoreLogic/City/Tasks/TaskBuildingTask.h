#pragma once
#include "SimpleTasks.h"
#include "Construction/Buildings/ConstructionSite.h"
#include "TaskBuildingTask.generated.h"

UCLASS()
class UTaskBuildingTask : public USimpleTask
{
	GENERATED_BODY()
public:
	
	void Init(const ITaskBuilding* InTaskBuilding);

	const ITaskBuilding* TaskBuilding;
};
