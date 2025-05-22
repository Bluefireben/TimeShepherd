#pragma once
#include "CoreMinimal.h"
#include "VillagerTask.generated.h"

UENUM()
enum class ETaskType
{
	Idle,
	TestTask
};

class AVillager;
class ATileGridInterface;
class AWorkBuilding;

class GAMECORE_API FVillagerTask
{
public:
	FVillagerTask();
	FVillagerTask(AWorkBuilding* InSourceBuilding, const ETaskType InTaskType, const uint8 InAmountOfWorkersNeeded, const uint16 InTotalTimeNeededInSeconds);

	//Basic Info
	AWorkBuilding* SourceBuilding;
	ATileGridInterface* TaskTile;
	ETaskType TaskType;
	uint8 AmountOfWorkersTotal;
	TArray<AVillager*> CurrentWorkers;

	uint8 GetPriority() const;
	bool AddWorker(AVillager* NewWorker);
	void RemoveWorker(AVillager* Worker);
	void OnFinish();
	float GetProgressInPercent() const;
	uint16 GetEstimatedRemainingTimeInSeconds() const;

	void Tick();

	//For Usage as a key in TMap
	bool operator==(const FVillagerTask OtherTask) const
	{
		return this == &OtherTask;
	}

private:
	//Task Progress
	//Idea: Task takes some total time. Each worker contributes 1 second per second => 3 Workers supply 3 seconds of WorkTime per second
	uint16 TotalTimeNeededInSeconds;
	uint16 ProvidedTimeInSeconds;
};

FORCEINLINE uint32 GetTypeHash(const FVillagerTask& VillagerTask)
{
	return FCrc::MemCrc32(&VillagerTask, sizeof VillagerTask);
}
