#include "CoreLogic/City/Tasks/SimpleTask.h"

void USimpleTask::MarkTaskDone()
{
}

void USimpleTask::CancelTask()
{
}

void USimpleTask::AssignWorker(AVillager* Villager)
{
}

USimpleTask* USimpleTask::MakeBasicTask(ATileGridInterface* InTargetTile, uint8* OpenSlots, const TTuple<FVillagerAction, FVillagerAction>& TaskDelegates)
{
	const auto Task = NewObject<USimpleTask>();
	Task->TargetTile = InTargetTile;
	Task->NumAdditionalWorkersRequired = OpenSlots;
	Task->OnStart = TaskDelegates.Key;
	Task->OnInterrupt = TaskDelegates.Value;

	return Task;
}

USimpleTask* USimpleTask::MakeResourceDeliveryTask()
{
	return nullptr;
}
