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
	virtual void Init(const UTileSpecificInformation* TileSpecificInformation) override;

	virtual bool CanConnect(const TSubclassOf<ATile> OtherTileClass, ERelativePosition RelativePosition) override;
	virtual void AddNeighborPreview(ERelativePosition RelativePosition) override;
	virtual void HandleConnectionLogic(ATile* OtherTile, ERelativePosition RelativePosition) override;

	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Entry; }

	virtual TArray<const ATile*> ResolvePath(const ABuildingBase* TargetBuilding) const override;

	//FORCEINLINE bool Enter(AVillager* Villager) const {return Building->Enter(Villager);};
private:
	ERelativePosition EntryPosition;
};
