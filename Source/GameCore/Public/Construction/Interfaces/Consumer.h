#pragma once
#include "Resources/ResourceTypes.h"
#include "Consumer.generated.h"

UCLASS()
class UConsumer final : public UObject
{
	GENERATED_BODY()
public:
	//Returns consumed resource types and their rate per minute
	TMap<EResourceType, uint32> GetDemand() const;
};
