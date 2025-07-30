#pragma once
#include "Building.h"
#include "Housing.generated.h"

UCLASS()
class AHousing : public ABuilding
{
	GENERATED_BODY()
public:
	virtual UUIData* GetInterface() override;

	TArray<AVillager*> Residents;
	int MaxResidents;
	int QualityOfLife;
};