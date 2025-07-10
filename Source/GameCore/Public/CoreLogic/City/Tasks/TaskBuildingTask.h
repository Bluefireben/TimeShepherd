#pragma once
#include "Construction/Buildings/ConstructionSite.h"
#include "CoreLogic/City/Tasks/TaskBase.h"
#include "TaskBuildingTask.generated.h"

UCLASS()
class UTaskBuildingTask : public UTaskBase
{
	GENERATED_BODY()
public:
	
	void Init(const ITaskBuilding* InTaskBuilding);

	const ITaskBuilding* TaskBuilding;
};
