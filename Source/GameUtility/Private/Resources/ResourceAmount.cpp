#include "Resources/ResourceAmount.h"

// --------------------------- ResourceAmount --------------------------------------

FResourceAmount::FResourceAmount()
{
	CurrentResources = {};
}

bool FResourceAmount::IsEmpty() const
{
	for (const auto Amount : CurrentResources)
	{
		if (Amount.Value != 0)
		{
			return false;
		}
	}
	return true;
}

// --------------------------------- ResourcePackage -----------------------------------

FResourcePackage::FResourcePackage(const TMap<EResourceType, uint32>& Resources)
{
	CurrentResources = Resources;
}

void FResourcePackage::Empty()
{
	CurrentResources = {};
}

void FResourcePackage::operator-=(const FResourcePackage& OtherResourceAmount)
{
	for (const auto ResourcePair : OtherResourceAmount)
	{
		*this -= ResourcePair;
	}
}

void FResourcePackage::operator-=(const TTuple<const EResourceType, const uint32>& Amount)
{
	checkf(CurrentResources[Amount.Key] >= Amount.Value, TEXT("Removing too many Resources from ResourceAmount"))
	CurrentResources[Amount.Key] -= Amount.Value;
}

void FResourcePackage::operator+=(const FResourcePackage& OtherResourceAmount)
{
	for (auto [ResourceType, Amount] : OtherResourceAmount)
	{
		CurrentResources[ResourceType] += Amount;
	}
}

void FResourcePackage::operator+=(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	if (CurrentResources.Contains(ResourceTuple.Key))
	{
		CurrentResources[ResourceTuple.Key] += ResourceTuple.Value;
	}
	else
	{
		CurrentResources.Add(ResourceTuple);
	}
}
