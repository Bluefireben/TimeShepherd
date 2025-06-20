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

class FResourceUtility
{
public:
	static float GetWeight(const EResourceType ResourceType)
	{
		//TODO ResourceWeight Asset
		return 1;
	}
};
