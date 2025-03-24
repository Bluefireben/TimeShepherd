#pragma once
#include "BuildingData.h"
#include "HousingData.generated.h"

UCLASS()
class ASSETS_API UHousingData final : public UBuildingData
{
	GENERATED_BODY()

public:
	uint8 Crowdedness;
	uint8 Quality;
};