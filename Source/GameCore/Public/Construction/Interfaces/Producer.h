#pragma once
#include "Resources/ResourceTypes.h"
#include "Producer.generated.h"

UCLASS()
class UProducer : public UObject
{
	GENERATED_BODY()
public:
	//Returns produced resource types and their rate per minute
	TMap<EResourceType, uint32> GetSupply() const;
};
