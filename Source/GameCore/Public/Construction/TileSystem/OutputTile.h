// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"

#include "BuildingTile.h"
#include "CoreLogic/Resources/ResourceStorages.h"
#include "OutputTile.generated.h"
/**
 *
 */
UCLASS()
class GAMECORE_API AOutputTile : public ABuildingTile
{
	GENERATED_BODY()

public:
	AOutputTile();

	virtual void Init(const UTileData* TileData, const ERelativePosition InFacingDirection) override;

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Output; }

	void TakeResources(const UResourceStorage ResourceAmountToFill) const;

private:
	UResourceStorage* StoredResources;
	ERelativePosition OutputPosition; //TODO Multiple Opens?
};
