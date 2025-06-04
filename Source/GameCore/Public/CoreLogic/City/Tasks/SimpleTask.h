#pragma once
#include "TileGridInterface.h"
#include "SimpleTask.generated.h"

class AVillager;
DECLARE_DELEGATE(FBasicDelegate)

UCLASS(Abstract)
class USimpleTask : public UObject
{
	GENERATED_BODY()
public:

	virtual TSubclassOf<USimpleTask> GetTaskClass() PURE_VIRTUAL(UTask::GetTaskClass(), return nullptr;);

	void MarkTaskDone();
	void CancelTask();
	void AssignWorker(AVillager* Villager);

	FBasicDelegate OnTaskDone;
	FBasicDelegate OnTaskCancelled;

	UPROPERTY()
	TArray<AVillager*> AssignedVillagers;

	UPROPERTY()
	uint8 NumRequestedWorkers; //Workers required in addition to already assigned ones

	UPROPERTY()
	ATileGridInterface* TargetTile;
};