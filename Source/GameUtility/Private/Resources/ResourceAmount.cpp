#include "Resources/ResourceAmount.h"

// --------------------------- ResourceAmount --------------------------------------

bool UResourceAmount::IsEmpty() const
{
	for (const auto Amount : StoredResources)
	{
		if (Amount.Value != 0)
		{
			return false;
		}
	}
	return true;
}

// --------------------------------- ResourcePackage -----------------------------------

UResourcePackage::UResourcePackage(const TMap<EResourceType, uint32>& Resources)
{
	StoredResources = Resources;
}

UResourcePackage::UResourcePackage(const TTuple<EResourceType, uint32>& Resources)
{
	StoredResources = TMap<EResourceType, uint32>{Resources};
}

void UResourcePackage::Empty()
{
	StoredResources = {};
}

void UResourcePackage::Add(const UResourcePackage* ResourcePackage)
{
	for (auto ResourcePair : *ResourcePackage)
	{
		Add(ResourcePair);
	}
}

void UResourcePackage::Add(const TTuple<EResourceType, uint32>& Amount)
{
	if (StoredResources.Contains(Amount.Key))
	{
		StoredResources[Amount.Key] += Amount.Value;
	}
	else
	{
		StoredResources.Add(Amount);
	}
}

void UResourcePackage::Add(const EResourceType ResourceType, const uint32 ResourceAmount)
{
	return Add({ResourceType, ResourceAmount});
}

void UResourcePackage::Remove(const UResourcePackage* ResourcePackage)
{
	for (const auto ResourcePair : *ResourcePackage)
	{
		Remove(ResourcePair);
	}
}

void UResourcePackage::Remove(const TTuple<EResourceType, uint32>& Amount)
{
	checkf(StoredResources[Amount.Key] >= Amount.Value, TEXT("Removing too many Resources from ResourceAmount"))
	StoredResources[Amount.Key] -= Amount.Value;
}

void UResourcePackage::Remove(const EResourceType ResourceType, const uint32 ResourceAmount)
{
	Remove({ResourceType, ResourceAmount});
}

TArray<EResourceType> UResourcePackage::GetResourceTypes() const
{
	TArray<EResourceType> ResourceTypes;
	for (const auto [ResourceType, Amount] : StoredResources)
	{
		if (Amount == 0) continue;
		ResourceTypes.Add(ResourceType);
	}
	return ResourceTypes;
}
