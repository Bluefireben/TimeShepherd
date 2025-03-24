#pragma once
#include "VillagerEnums.generated.h"

//TODO Deprecated
UENUM()
enum class EVillagerCorruptionLevel
{
	Healthy,
	Infected,
	SlightlyCorrupted,
	Corrupted,
	GreatlyCorrupted,
	CompletelyCorrupted
};

static void IncreaseCorruptionLevel(EVillagerCorruptionLevel& CorruptionBefore)
{
	if (CorruptionBefore == EVillagerCorruptionLevel::CompletelyCorrupted) return;
	CorruptionBefore = static_cast<EVillagerCorruptionLevel>(static_cast<int>(CorruptionBefore) + 1);
}

static void DecreaseCorruptionLevel(EVillagerCorruptionLevel& CorruptionBefore)
{
	if (CorruptionBefore == EVillagerCorruptionLevel::Healthy) return;
	CorruptionBefore = static_cast<EVillagerCorruptionLevel>(static_cast<int>(CorruptionBefore) - 1);
}
