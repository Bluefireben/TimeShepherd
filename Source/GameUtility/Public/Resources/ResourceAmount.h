#pragma once
#include "ResourceTypes.h"
#include "ResourceAmount.generated.h"

UCLASS(BlueprintType)
class GAMEUTILITY_API UResourceAmount : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TMap<EResourceType, uint32> StoredResources;

	//Iterators
	TMap<EResourceType, uint32>::TRangedForConstIterator begin() const { return StoredResources.begin(); }
	TMap<EResourceType, uint32>::TRangedForConstIterator end() const { return StoredResources.end(); }

	TMap<EResourceType, uint32>::TRangedForIterator begin() { return StoredResources.begin(); }
	TMap<EResourceType, uint32>::TRangedForIterator end() { return StoredResources.end(); }

	uint32 Get(const EResourceType ResourceType) const {return StoredResources.Contains(ResourceType) ? StoredResources[ResourceType] : 0;}

	bool IsEmpty() const;
};

UCLASS(BlueprintType)
class GAMEUTILITY_API UResourcePackage final : public UResourceAmount
{
	GENERATED_BODY()
public:
	UResourcePackage() = default;

	explicit UResourcePackage(const TMap<EResourceType, uint32>& Resources);
	explicit UResourcePackage(const TTuple<EResourceType, uint32>& Resources);

	//Should never be used for actual containers, manual emptying can result in reserved resources not being available!
	void Empty();

	void Add(const UResourcePackage* ResourcePackage);
	void Add(const TTuple<EResourceType, uint32>& Amount);
	void Add(const EResourceType ResourceType, const uint32 ResourceAmount);
	void Remove(const UResourcePackage* ResourcePackage);
	void Remove(const TTuple<EResourceType, uint32>& Amount);
	void Remove(const EResourceType ResourceType, const uint32 ResourceAmount);
	TArray<EResourceType> GetResourceTypes() const; //TODO Deprecated?
};
