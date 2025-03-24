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
	virtual void Init(const UTileSpecificInformation* TileSpecificInformation) override;
	FORCEINLINE void SetupStorageLink(FStationaryResourceStorage* InResourceStorage) { ResourceStorage = InResourceStorage; }

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Entry; }

	void AddResources(FResourceAmount& ResourceAmount) const;

private:
	ERelativePosition InputPosition;
	FStationaryResourceStorage* ResourceStorage;
};
