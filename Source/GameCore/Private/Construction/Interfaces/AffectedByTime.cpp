#include "Construction/Interfaces/AffectedByTime.h"

IAffectedByTime::IAffectedByTime()
{
	SpeedOfTime = 1;
}

void IAffectedByTime::UpdateSpeedOfTime(const FGuid Guid, const float NewSpeed)
{
	//TODO Adding new Towers should be a different function or rename this func
	//needs a different name
	if (!AffectingClockTowers.Contains(Guid))
	{
		AffectingClockTowers.Add(Guid, NewSpeed);
	}
	else
	{
		AffectingClockTowers[Guid] = NewSpeed;
	}
	TArray<float> SpeedsOfTime;
	AffectingClockTowers.GenerateValueArray(SpeedsOfTime);
	float Sum = 0;
	for (const auto InputSpeedOfTime : SpeedsOfTime)
	{
		Sum += InputSpeedOfTime;
	}
	SpeedOfTime = Sum / SpeedsOfTime.Num();
}
