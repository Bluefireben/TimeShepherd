#pragma once
#include "CoreMinimal.h"
#include "CoreLogic/Villagers/Villager.h"
#include "Religion.h"

class FReligionDistribution //TODO
{
public:
	FReligionDistribution();

	void HandlePrayer(const FPrayer& Prayer);

private:
	TMap<AVillager*, FBeliefs> VillagerBeliefs;
	TMap<EReligion, uint32> FaithPerReligion;
	TMap<EReligion, uint32> FanaticismPerReligion;
	uint32 TotalFaith;
};
