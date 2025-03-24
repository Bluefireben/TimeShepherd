#pragma once
#include "CoreLogic/Villagers/Villager.h"

enum class EReligion
{
	MainReligion,
	Chosen,
	Spiritualists,
	Technocrats
};

struct FBeliefs
{
	uint32 Faith;
	uint32 Fanaticism;
};

/// Used for communication between Villager praying at holy site and City
struct FPrayer
{
	FPrayer(const AVillager* InVillager, const EReligion InReligion, const uint32 InFaith, const uint32 InFanaticism = 0):
		Villager(InVillager), Religion(InReligion), Beliefs(InFaith, InFanaticism)
	{
	}

	const AVillager* Villager;
	EReligion Religion;
	FBeliefs Beliefs;
};
