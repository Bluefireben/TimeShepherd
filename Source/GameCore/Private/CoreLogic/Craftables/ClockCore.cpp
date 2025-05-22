#include "CoreLogic/Craftables/ClockCore.h"

AClockCore::AClockCore() : TimeCrystal()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
}

void AClockCore::Init(const FTimeCrystal& InTimeCrystal)
{
	TimeCrystal = InTimeCrystal;
	MaxRange = TimeCrystal.MaxRange;
}

const float* AClockCore::GetTimeFlow() const
{
	return &TimeCrystal.TimeFlow;
}
