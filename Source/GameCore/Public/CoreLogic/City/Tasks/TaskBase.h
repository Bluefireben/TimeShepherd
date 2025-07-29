#pragma once
#include "SimpleTasks.h"
#include "TaskBase.generated.h"

UCLASS()
class UTaskBase : public UObject
{
	GENERATED_BODY()
public:
	virtual USimpleTask* GetNextStep() PURE_VIRTUAL(UTask::GetNextStep(), return nullptr;);
	
	ENextTaskStep NextTaskStep;
	
	FSimpleDelegate OnCancel;
};

UCLASS()
class UMultiTargetTask : public UTaskBase
{
	GENERATED_BODY()
public:
	FORCEINLINE TArray<const ATileGridInterface*>& GetRemainingTargets() {return RemainingTargets;}
	void ReorderTargets(const TArray<const ATileGridInterface*>& NewOrder);

protected:
	UPROPERTY()
	TArray<const ATileGridInterface*> RemainingTargets;
	
};