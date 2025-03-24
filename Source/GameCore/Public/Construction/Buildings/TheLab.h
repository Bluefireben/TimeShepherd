#pragma once
#include "BuildingWithInput.h"
#include "WorkBuilding.h"
#include "TheLab.generated.h"

UCLASS()
class ATheLab : public AWorkBuilding, public IBuildingWithInput
{
	GENERATED_BODY()

public:
	virtual void RegisterTiles() override;
};
