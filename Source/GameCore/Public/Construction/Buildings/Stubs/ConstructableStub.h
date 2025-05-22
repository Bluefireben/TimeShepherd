#pragma once

#include "BuildingAssets/ConstructableData.h"
#include "BuildingAssets/TileData.h"
#include "GameFramework/Actor.h"
#include "Enums/Enums.h"
#include "Resources/ResourceAmount.h"
#include "Enums/PositionalEnums.h"
#include "Components/StaticMeshComponent.h"
#include "ConstructableStub.generated.h"

class AGridHex;

USTRUCT()
struct FModifiedTile
{
	GENERATED_BODY()
	FModifiedTile() : ModifiedTile(), TileIndexAdjacentTo(0), Position(TopRight)
	{
	}

	FModifiedTile(ATileGridInterface* InModifiedTile, const uint8 InTileIndexAdjacentTo, const ERelativePosition InPosition) :
		ModifiedTile(InModifiedTile), TileIndexAdjacentTo(InTileIndexAdjacentTo), Position(InPosition)
	{
	}

	UPROPERTY()
	ATileGridInterface* ModifiedTile;

	uint8 TileIndexAdjacentTo;
	ERelativePosition Position;
};

UCLASS(Abstract)
class AConstructableStub : public AActor
{
	GENERATED_BODY()

public:
	AConstructableStub();

	virtual void Destroyed() override;
	virtual void Init(UConstructableData* InConstructableData);

	virtual EPositionInHex GetCenterPositionType() const PURE_VIRTUAL(AConstructableStub::GetCenterPositionType(),
	                                                                  return {EPositionInHex::Uninitialized};);
	virtual FResourcePackage GetCost() const PURE_VIRTUAL(AConstructableStub::GetCost(), return {};);
	TTuple<UStaticMesh*, FRotator> GetFinalMeshAndRotation() const;

	virtual TArray<AGridHex*> GetInvalidHexes(const TArray<AGridHex*>& Hexes) const PURE_VIRTUAL(
		AConstructableStub::GetInvalidHexes(), return {};);

	virtual void UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid);
	virtual void ConnectTiles(TArray<ATileGridInterface*>& ConstructableTiles) PURE_VIRTUAL(AConstructableStub::ConnectTiles()); //TODO const Ref?
	virtual void Rotate(ERotationDirection RotationDirection) PURE_VIRTUAL(AConstructableStub::RotateTiles());

	UConstructableData* GetConstructableData() const { return ConstructableData; }
	void DisplayValidity(bool IsValid) const;
	UStaticMesh* GetMesh() const; //TODO needed?

protected:
	UPROPERTY()
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY()
	TArray<FModifiedTile> ModifiedTilePreviews;

	UPROPERTY()
	UConstructableData* ConstructableData;

	EPositionInHex CenterPositionType;

	//Util function for GetFinalMeshAndRotation to access children's final mesh
	virtual UStaticMesh* GetFinalMesh() const PURE_VIRTUAL(AConstructableStub::GetFinalMesh(), return nullptr;);
};
