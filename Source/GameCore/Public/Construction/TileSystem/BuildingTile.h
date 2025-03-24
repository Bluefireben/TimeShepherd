// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Tile.h"
#include "BuildingAssets/TileSpecificInfo.h"
#include "BuildingTile.generated.h"

class ABuilding;

UCLASS(Abstract)
class ABuildingTile : public ATile
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	ABuilding* Building;

public:
	ABuildingTile();

	virtual void Init(const UTileSpecificInformation* TileSpecificInformation) PURE_VIRTUAL(ABuildingTile::Init())

	void SetBuilding(ABuilding* InBuilding);
	virtual void RemoveNeighborPreview() const override {} //TODO
	FORCEINLINE ABuilding* GetBuilding() const { return Building; }

	virtual TArray<const ATile*> ResolvePath(const ABuildingBase* TargetBuilding) const override;

private:
	virtual float GetTimeMultiplier() override;
};
