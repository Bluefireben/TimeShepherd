#pragma once

enum class ETaskResultType
{
	TaskDone,
	TaskWaiting,
	FollowupTask
};

struct FTaskQueryResult
{
	using FResultType = TVariant<class UTaskBase*, float>;
	FResultType Value;
	ETaskResultType ResultType;
	
	explicit FTaskQueryResult() : Value(FResultType()), ResultType(ETaskResultType::TaskDone)
	{}

	static FTaskQueryResult MakeFollowUp(UTaskBase* Task)
	{
		FTaskQueryResult Result;
		Result.Value.Set<UTaskBase*>(Task);
		Result.ResultType = ETaskResultType::FollowupTask;
		return Result;
	}

	static FTaskQueryResult MakeWait(const float Seconds)
	{
		FTaskQueryResult Result;
		Result.Value.Set<float>(Seconds);
		Result.ResultType = ETaskResultType::TaskWaiting;
		return Result;
	}

	static FTaskQueryResult MakeFinished()
	{
		return FTaskQueryResult();
	}
};
