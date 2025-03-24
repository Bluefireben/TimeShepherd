#pragma once
#include "UObject/Interface.h"
#include "AffectedByTime.generated.h"

UINTERFACE(MinimalAPI)
class UAffectedByTime : public UInterface
{
	GENERATED_BODY()
};

class GAMECORE_API IAffectedByTime
{
	GENERATED_BODY()

public:
	IAffectedByTime();

	virtual void UpdateSpeedOfTime(const FGuid Guid, const float NewSpeed);
	float GetSpeedOfTime() const { return SpeedOfTime; }

protected:
	TMap<FGuid, float> AffectingClockTowers; //Actor GUID, SpeedOfTime emitted
	float SpeedOfTime;
};
