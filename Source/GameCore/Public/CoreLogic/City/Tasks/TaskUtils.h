#pragma once
#include "Resources/ResourceTypes.h"

enum class ETaskResultType
{
	TaskDone,
	TaskWaiting,
	TaskUnaffordable,
	ResourceGatheringComplete,
	FollowupTask
};

enum class ENextTaskStep
{
	Initialized,
	PlanRoute,
	FollowRoute,
	Paused,
	PickUpResources,
	DropOffResources,
	Building,
	Working,
};

struct FTaskStatus
{ //TODO add string as task description
	using FResultType = TVariant<class UTaskWrapper*, float, const class UResourcePackage*>;
	
	FResultType Value;
	ETaskResultType ResultType;
	
	explicit FTaskStatus() : Value(FResultType()), ResultType(ETaskResultType::TaskDone)
	{}

	static FTaskStatus MakeFollowUp(UTaskWrapper* Task)
	{
		return MakeStatus(ETaskResultType::FollowupTask, Task);
	}

	static FTaskStatus MakeWait(const float Seconds)
	{
		return MakeStatus(ETaskResultType::TaskWaiting, Seconds);
	}

	static FTaskStatus MakeFinished()
	{
		return FTaskStatus();
	}

	static FTaskStatus MakeUnaffordable(const UResourcePackage* CostPackage)
	{
		return MakeStatus(ETaskResultType::TaskUnaffordable, CostPackage);
	}

	static FTaskStatus MakeResourceGatheringComplete(const UResourcePackage* CostPackage)
	{
		return MakeStatus(ETaskResultType::ResourceGatheringComplete, CostPackage);
	}
	
	template<typename ValueType>
	static FTaskStatus MakeStatus(const ETaskResultType ResultType, const ValueType Value)
	{
		FTaskStatus Result;
		Result.Value.Set<ValueType>(Value);
		Result.ResultType = ResultType;
		return Result;
	}
};
