#pragma once
#include "TileData.h"
#include "Resources/ResourceAmount.h"
#include "Enums/ConstructionEnums.h"
#include "GridHex.h"
#include "ConstructableData.generated.h"

UCLASS(Abstract, HideCategories=("ChangedViaEditor"))
class UConstructableData : public UObject
{
	GENERATED_BODY()

public:
	UConstructableData();

	UPROPERTY(EditAnywhere)
	FString Name;

	UPROPERTY(EditAnywhere)
	FString ToolTip;

	UPROPERTY(EditAnywhere)
	FResourcePackage Cost;

	UPROPERTY(EditAnywhere, Category="ChangedViaEditor")
	TArray<UTileData*> Tiles; //Index 0 = Center

	UPROPERTY(EditAnywhere, Category="ChangedViaEditor")
	EPositionInHex CenterPositionType;

	UPROPERTY(EditAnywhere)
	EConstructableType ConstructableType; //TODO Check if required
};
