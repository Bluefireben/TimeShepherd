// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "ConstructableStub.h"
#include "Construction/Util/ConstructionUtility.h"
#include "Construction/Util/RotatableTileDataArray.h"
#include "CoreMinimal.h"
#include "BuildingStub.generated.h"

class UBuildingData;
class AGridHex;

UCLASS()
class ABuildingStub : public AConstructableStub
{
	GENERATED_BODY()

public:
	ABuildingStub();

	virtual void Init(UConstructableData* InConstructableData) override;

	//Overrides
	virtual void Rotate(ERotationDirection RotationDirection) override;
	virtual void UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid) override;
	virtual void ConnectTiles(TArray<ATile*>& ConstructableTiles) override;
	virtual FResourcePackage GetCost() const override;
	virtual UStaticMesh* GetFinalMesh() const override;
	virtual TArray<AGridHex*> GetInvalidHexes(const TArray<AGridHex*>& Hexes) const override;
	virtual EPositionInHex GetCenterPositionType() const override;

	//Getters
	EConstructableType GetBuildingType() const;
	FRotatableTileDataArray GetTileDataArray() const {return TileDataArray;}

private:
	ERelativePosition FacingDirection;

	void HideAllConnections();
	void DisplayConnection(uint8 Index, const FVector& TileLocation, ERelativePosition RelativePosition);

	//TODO Do we even need rotatable tiledata, seems useless now?
	FRotatableTileDataArray TileDataArray;

	UPROPERTY()
	TMap<const UTileData* const, UStaticMeshComponent*> ConnectionComponents;

	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
