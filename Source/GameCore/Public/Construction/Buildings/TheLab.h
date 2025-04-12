#pragma once
#include "WorkBuilding.h"
#include "TheLab.generated.h"

UCLASS()
class ATheLab : public AWorkBuilding
{
	GENERATED_BODY()

public:
	virtual void RegisterTiles() override;
};
