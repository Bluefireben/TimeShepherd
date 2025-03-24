#pragma once
#include "CustomLogs.h"

template <typename T>
class TEnumBitFlag
{
public:
	TEnumBitFlag()
	{
		if (!std::is_convertible<T, int>())
		{
			UE_LOG(LogCycleError, Warning, TEXT("Invalid template Type in EnumBitFlag"))
		}
	}

	void SetAllTrue()
	{
		Flag |= ~Flag;
	}

	void AddValue(T NewValue)
	{
		const int BitPosition = static_cast<int>(NewValue);
		if (BitPosition > 31)
		{
			UE_LOG(LogCycleError, Warning, TEXT("BitPosition to access is out of range"));
			return;
		}
		Flag |= 1 << BitPosition;
	}

	void RemoveValue(T Value)
	{
		const int BitPosition = static_cast<int>(Value);
		if (BitPosition > 31)
		{
			UE_LOG(LogCycleError, Warning, TEXT("BitPosition to access is out of range"));
			return;
		}
		Flag &= ~(1 << BitPosition);
	}

	bool operator[](T Value) const
	{
		const int BitPosition = static_cast<int>(Value);
		if (BitPosition > 31)
		{
			UE_LOG(LogCycleError, Warning, TEXT("BitPosition to access is out of range"));
			return false;
		}
		return Flag & 1 << BitPosition;
	}

private:
	uint32 Flag = 0;
};
