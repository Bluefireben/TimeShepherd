// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ABuildingBase.h"
#include "PathfindingNode.h"
#include "Construction/Buildings/ClockTower.h"
#include "Interfaces/ObjectSelection.h"
#include "GameFramework/Actor.h"
#include "Engine/StaticMesh.h"

#include "Construction/Interfaces/AffectedByTime.h"

#include "Building.generated.h"

class ABuildingTile;
class ARoadTile;
class AVillager;

//TODO Abstract?

UCLASS()
class ABuilding : public ABuildingBase //TODO Rename
{
	GENERATED_BODY()

public:
	//Initialization
	ABuilding();

	void Init(const TArray<ABuildingTile*>& BuildingTileArray, UCity* InCorrespondingCity,
	          UStaticMesh* StaticMesh);

	/**
	 * @brief Activates the Building to interact with the outside world
	 */
	void Start() { Active = true; }

	//Overrides
	UFUNCTION(BlueprintCallable)
	virtual UUIData* GetInfo() override;

	virtual bool Enter(AVillager* Villager);
	virtual void Exit(AVillager* Villager);

	FORCEINLINE UCity* GetCorrespondingCity() const { return City; }
	void AddNeighbor(const ERelativePosition NeighborPosition, const ARoadTile* Neighbor);
	virtual void Destroy();

protected:
	bool Active;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void RegisterTiles(); //TODO Check TileTypes and set dependencies like Input/OutputTiles (in subclasses)

	UPROPERTY()
	TArray<AVillager*> Villagers;
	uint8 TotalVillagerSpace;

	//IAffectedByTime overrides
	virtual void Tick(float DeltaSeconds) override;
};



UCLASS(BlueprintType)
class GAMECORE_API UBuildingInfo : public UGeneralObjectInfo
{
	GENERATED_BODY()
public:
	UBuildingInfo();

	FIntVector2 Size;
	//TODO Implement
};
