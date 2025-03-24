#include "CoreLogic/City/ReligionDistribution.h"

FReligionDistribution::FReligionDistribution()
{
}

void FReligionDistribution::HandlePrayer(const FPrayer& Prayer)
{
	const auto PrayingVillager = Prayer.Villager;
	const auto OldBeliefs = VillagerBeliefs[PrayingVillager];
	const auto NewBeliefs = Prayer.Beliefs;

	VillagerBeliefs[PrayingVillager] = NewBeliefs;
	FaithPerReligion[Prayer.Religion] += NewBeliefs.Faith - OldBeliefs.Faith;
	FanaticismPerReligion[Prayer.Religion] += NewBeliefs.Fanaticism - OldBeliefs.Fanaticism;
	TotalFaith += NewBeliefs.Faith - OldBeliefs.Faith;
}
