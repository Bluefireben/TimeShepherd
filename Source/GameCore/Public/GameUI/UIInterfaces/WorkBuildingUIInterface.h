#pragma once
#include "Interfaces/ObjectSelection.h"
#include "WorkBuildingUIInterface.generated.h"

class ABuilding;

UCLASS()
class UWorkBuildingUIInterface : public UGeneralObjectInfo
{
	GENERATED_BODY()
public:
	void Init(const ABuilding* InBuilding);

private:
	UPROPERTY()
	const ABuilding* Building;
};
