// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"

#include "BuildingTile.h"
#include "Resources/ResourceAmount.h"
#include "CoreLogic/Resources/ResourceStorages.h"
#include "InputTile.generated.h"
/**
 *
 */
UCLASS()
class GAMECORE_API AInputTile : public ABuildingTile
{
	GENERATED_BODY()

public:
	AInputTile();
	virtual void Init(const UTileData* TileData, const ERelativePosition InFacingDirection) override;
	FORCEINLINE void SetupStorageLink(UStationaryResourceStorage* InResourceStorage) { ResourceStorage = InResourceStorage; }

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Entry; }

	void AddResources(UResourceAmount& ResourceAmount) const;

private:
	ERelativePosition InputPosition;
	UStationaryResourceStorage* ResourceStorage;
};
