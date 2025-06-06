#pragma once
#include "TaskTarget.h"
#include "SimpleTask.generated.h"

class AVillager;

UCLASS()
class USimpleTask : public UObject
{
	GENERATED_BODY()
public:

	virtual TSubclassOf<USimpleTask> GetTaskClass() PURE_VIRTUAL(UTask::GetTaskClass(), return nullptr;);

	void MarkTaskDone();
	void CancelTask();
	void AssignWorker(AVillager* Villager);

	FVillagerAction OnStart;
	TOptional<FVillagerAction> OnInterrupt;

	uint8* NumAdditionalWorkersRequired;

	UPROPERTY()
	ATileGridInterface* TargetTile;


	UPROPERTY()
	bool CanInterrupt;
	UPROPERTY()
	float TaskDuration;

	//Construction, Work, Pray, Idle, Sleep
	static USimpleTask* MakeBasicTask(ATileGridInterface* InTargetTile, uint8* OpenSlots, const TTuple<FVillagerAction, FVillagerAction>& TaskDelegates);
	static USimpleTask* MakeResourcePickupTask(ATileGridInterface* InTargetTile, uint8 OpenSlots, const TTuple<FVillagerAction, FVillagerAction>& InOnInterrupt);
	static USimpleTask* MakeResourceDeliveryTask();
};