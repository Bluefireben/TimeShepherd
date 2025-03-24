#pragma once
#include "ResourceTypes.generated.h"

UENUM()
enum class EResourceType
{
	Wood,
	Iron,
	Gold,
	Faith,
	NotImplementedYet
};

static float GetWeightOfResourceUnit(const EResourceType ResourceType)
{
	//TODO ResourceWeight Asset
	return 1;
}
