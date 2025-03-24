#pragma once
#include "Construction/Buildings/Building.h"

struct FVillagerNeedsHandler
{
	ABuilding* Home; //TODO Replace with AHousing
	float Hunger;
	float OtherBonuses;

	uint16 GetHappiness();

	void AddRestedness()
	{
	} //TODO Implement
};
