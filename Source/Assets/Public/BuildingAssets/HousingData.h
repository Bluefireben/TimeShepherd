#pragma once
#include "BuildingData.h"
#include "HousingData.generated.h"

UCLASS(BlueprintType)
class ASSETS_API UHousingData final : public UConstructableData
{
	GENERATED_BODY()

public:
	UHousingData();

	uint8 Crowdedness;
	uint8 Quality;
};