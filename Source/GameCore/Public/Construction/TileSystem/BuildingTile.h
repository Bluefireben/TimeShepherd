// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TileGridInterface.h"
#include "BuildingTile.generated.h"

class UTileData;
class ABuilding;

UCLASS(Abstract)
class ABuildingTile : public ATileGridInterface
{
	GENERATED_BODY()

public:
	ABuildingTile();

	virtual void Init(const UTileData* TileData, ERelativePosition InFacingDirection);

	virtual void RemoveNeighborPreview() const override {} //TODO

	virtual TArray<const ATileGridInterface*> ResolvePath(const ATileGridInterface* TargetTile) const override;

	virtual void SetActive(bool InActive) override;
protected:
	ERelativePosition FacingDirection;
};
