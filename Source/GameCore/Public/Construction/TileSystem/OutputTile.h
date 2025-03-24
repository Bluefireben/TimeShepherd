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

	virtual void Init(const UTileSpecificInformation* TileSpecificInformation) override;

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Output; }

	void TakeResources(const FResourceStorage ResourceAmountToFill) const;

private:
	FResourceStorage* StoredResources;
	ERelativePosition OutputPosition; //TODO Multiple Opens?
};
