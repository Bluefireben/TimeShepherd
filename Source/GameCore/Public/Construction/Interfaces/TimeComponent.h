#pragma once
#include "UObject/Interface.h"
#include "CoreLogic/Craftables/ClockCore.h"
#include "TimeComponent.generated.h"

class AClockTower;

DECLARE_DELEGATE_OneParam(FTimeFlowChanged, float)

UCLASS()
class GAMECORE_API UTimeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTimeComponent();
	FTimeFlowChanged OnTimeFlowChanged;

	void AddClockCore(const float* TimeFlowPtr) {ClockCoreTimeFlows.Add(TimeFlowPtr);}
	void RemoveClockCore(const float* TimeFlowPtr) {ClockCoreTimeFlows.Remove(TimeFlowPtr);}

protected:
	UPROPERTY()
	AClockTower* CorrespondingClockTower;
	TArray<const float*> ClockCoreTimeFlows;
};
