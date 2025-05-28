#pragma once
#include "Building.h"
#include "Housing.generated.h"

UCLASS()
class AHousing : public ABuilding
{
	GENERATED_BODY()
public:
	virtual UUIData* GetInfo() const override;

	TArray<AVillager*> Residents;
	int MaxResidents;
	int QualityOfLife;
};

UCLASS(BlueprintType)
class GAMECORE_API UHousingInfo : public UBuildingInfo
{
	GENERATED_BODY()

public:
	UHousingInfo();

	UPROPERTY(BlueprintReadOnly)
	TArray<AVillager*> Residents;

	UPROPERTY(BlueprintReadOnly)
	int MaxResidents;

	UPROPERTY(BlueprintReadOnly)
	int QualityOfLife;
};