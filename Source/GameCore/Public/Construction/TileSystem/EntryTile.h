// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BuildingTile.h"
#include "Enums/Enums.h"
#include "CoreLogic/Villagers/VillagerBehaviour.h"
#include "EntryTile.generated.h"
/**
 *
 */
UCLASS()
class GAMECORE_API AEntryTile : public ABuildingTile
{
	GENERATED_BODY()

public:
	virtual void Init(const UTileData* TileData, const ERelativePosition InFacingDirection) override;

	virtual bool CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, ERelativePosition RelativePosition) override;
	virtual void AddNeighborPreview(ERelativePosition RelativePosition) override;
	virtual void HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition) override;

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Entry; }

	virtual TArray<const ATileGridInterface*> ResolvePath(const ATileGridInterface* TargetTile) const override;

	//FORCEINLINE bool Enter(AVillager* Villager) const {return Building->Enter(Villager);};
private:
	ERelativePosition EntryPosition;
};
