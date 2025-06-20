#pragma once
#include "TaskTarget.h"
#include "SimpleTask.generated.h"

class AVillager;

UCLASS()
class USimpleTask : public UObject
{
	GENERATED_BODY()
public:
	void MarkTaskDone();
	void CancelTask();
	void AssignWorker(AVillager* Villager);

	TMap<ETaskActionType, UFunction*> TaskActions;
	UPROPERTY()
	UObject* TaskTarget;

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
	static USimpleTask* MakeBasicTask(ATileGridInterface* InTargetTile, uint8* OpenSlots, const TMap<ETaskActionType, UFunction*>& TaskDelegates);
	static USimpleTask* MakeResourcePickupTask(ATileGridInterface* InTargetTile, uint8 OpenSlots, const TTuple<FVillagerAction, FVillagerAction>& InOnInterrupt);
	static USimpleTask* MakeResourceDeliveryTask();
};