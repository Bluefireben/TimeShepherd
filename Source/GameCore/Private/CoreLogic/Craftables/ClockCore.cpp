#include "CoreLogic/Craftables/ClockCore.h"

AClockCore::AClockCore() : TimeCrystal()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RangeMesh = CreateDefaultSubobject<UStaticMeshComponent>("RangeMesh");
}

void AClockCore::Init(const FTimeCrystal& InTimeCrystal)
{
	//TODO How make Static, wth?
	TimeCrystal = InTimeCrystal;

	RangeMesh->SetWorldScale3D(FVector(InTimeCrystal.MaxRange, InTimeCrystal.MaxRange, 1));
}

float AClockCore::GetRange() const
{
	return PercentageUsage * TimeCrystal.MaxRange;
}

void AClockCore::SetPercentageUsage(const float NewPercentageUsage)
{
	PercentageUsage = NewPercentageUsage;
	//RangeMesh->SetWorldScale3D(FVector(TimeCrystal.MaxRange * PercentageUsage, TimeCrystal.MaxRange * PercentageUsage, 1));
}
