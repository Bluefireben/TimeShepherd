// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TileGridInterface.h"
#include "BuildingAssets/TileSpecificInfo.h"
#include "Construction/Buildings/Building.h"
#include "BuildingTile.generated.h"

class UTileData;
class ABuilding;

UCLASS(Abstract)
class ABuildingTile : public ATileGridInterface
{
	GENERATED_BODY()

protected:
	UPROPERTY()
	ABuilding* Building; //TODO Constable?

public:
	ABuildingTile();

	virtual void Init(const UTileData* TileData, ABuilding* InBuilding);

	virtual void RemoveNeighborPreview() const override {} //TODO
	FORCEINLINE ABuilding* GetBuilding() const { return Building; }

	virtual TArray<const ATileGridInterface*> ResolvePath(const IPathfindingNode* TargetBuilding) const override;

	virtual void SetActive(bool InActive) override;
protected:
	//For property access in subclasses
	ERelativePosition GetFacingDirection() const {return Building->FacingDirection;}

private:
};
