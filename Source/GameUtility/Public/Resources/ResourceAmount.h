#pragma once
#include "ResourceTypes.h"
#include "ResourceAmount.generated.h"

USTRUCT(BlueprintType)
struct GAMEUTILITY_API FResourceAmount
{
	GENERATED_BODY()

	virtual ~FResourceAmount() = default;
	FResourceAmount();

	UPROPERTY(EditAnywhere)
	TMap<EResourceType, uint32> CurrentResources;

	//Iterators
	TMap<EResourceType, uint32>::TRangedForConstIterator begin() const { return CurrentResources.begin(); }
	TMap<EResourceType, uint32>::TRangedForConstIterator end() const { return CurrentResources.end(); }

	TMap<EResourceType, uint32>::TRangedForIterator begin() { return CurrentResources.begin(); }
	TMap<EResourceType, uint32>::TRangedForIterator end() { return CurrentResources.end(); }

	bool IsEmpty() const;
};

USTRUCT(BlueprintType)
struct GAMEUTILITY_API FResourcePackage final : public FResourceAmount
{
	GENERATED_BODY()

	FResourcePackage() = default;

	explicit FResourcePackage(const TMap<EResourceType, uint32>& Resources);

	//Should never be used for actual containers, manual emptying can result in reserved resources not being available!
	void Empty();

	void operator-=(const FResourcePackage& OtherResourceAmount);
	void operator-=(const TTuple<const EResourceType, const uint32>& Amount);
	void operator+=(const FResourcePackage& OtherResourceAmount);
	//TODO Review whether ResourceAmount is needed or can be specified to resourcePackage
	void operator+=(const TTuple<EResourceType, uint32>& ResourceTuple);
};
