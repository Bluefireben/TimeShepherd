#include "CoreLogic/City/Tasks/SimpleTask.h"

void USimpleTask::MarkTaskDone()
{
	OnTaskDone.Execute();
}

void USimpleTask::CancelTask()
{
	OnTaskCancelled.Execute();
}

void USimpleTask::AssignWorker(AVillager* Villager)
{
	AssignedVillagers.Add(Villager);
}
