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

struct FTaskStatus
{
	using FResultType = TVariant<class USimpleTask*, float, const class UResourcePackage*>;
	FResultType Value;
	ETaskResultType ResultType;
	
	explicit FTaskStatus() : Value(FResultType()), ResultType(ETaskResultType::TaskDone)
	{}

	static FTaskStatus MakeFollowUp(USimpleTask* Task)
	{
		return MakeStatus(Task, ETaskResultType::FollowupTask);
	}

	static FTaskStatus MakeWait(const float Seconds)
	{
		return MakeStatus(Seconds, ETaskResultType::TaskWaiting);
	}

	static FTaskStatus MakeFinished()
	{
		return FTaskStatus();
	}

	static FTaskStatus MakeUnaffordable(const UResourcePackage* CostPackage)
	{
		return MakeStatus(CostPackage, ETaskResultType::TaskUnaffordable);
	}

	static FTaskStatus MakeResourceGatheringComplete(const UResourcePackage* CostPackage)
	{
		return MakeStatus(CostPackage, ETaskResultType::ResourceGatheringComplete);
	}
	
	template<typename ValueType>
	static FTaskStatus MakeStatus(const ValueType Value, const ETaskResultType ResultType)
	{
		FTaskStatus Result;
		Result.Value.Set<ValueType>(Value);
		Result.ResultType = ResultType;
		return Result;
	}
};
