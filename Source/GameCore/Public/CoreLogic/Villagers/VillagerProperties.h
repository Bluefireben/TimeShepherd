#pragma once
#include "CoreMinimal.h"

struct FAge
{
	FAge(uint32 ClockTicks)
	{
	} //TODO Define year in clockticks

	uint8 Years;
	uint8 Months;
	uint8 Days;
};

class FVillagerProperties
{
public:
	//Basic Info
	FString Name;
	uint16 Happiness;

	uint32 AgeInClockTicks;
	FAge GetAge() const { return FAge(AgeInClockTicks); }

	//Other Stats
	uint8 Restedness;


	//Carrying
	uint16 CurrentWeightCarried;
	uint16 MaximumCarryingCapacity;
};
