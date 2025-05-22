// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enums/ConstructionEnums.h"
#include "Enums/PositionalEnums.h"
#include "TileGridInterface.generated.h"

class IPathfindingNode;
class AGridHex;

UCLASS()
class GRID_API ATileGridInterface : public AActor
{
	GENERATED_BODY()
public:
	ATileGridInterface();
	virtual ~ATileGridInterface() = default;

	static void ConnectTiles(ATileGridInterface* TileA, ATileGridInterface* TileB, const ERelativePosition RelativePositionBtoA)
	{
		TileA->ConnectToTile(TileB, RelativePositionBtoA);
		TileB->ConnectToTile(TileA, InvertPosition(RelativePositionBtoA));
	}

	virtual ETileType GetTileType() const PURE_VIRTUAL(ATile::GetTileType(), return ETileType::NotImplementedYet;);
	virtual bool CanConnect(TSubclassOf<ATileGridInterface> OtherTileClass, const ERelativePosition RelativePosition) PURE_VIRTUAL(ATile::CanConnect(), return false;)
	virtual void ConnectToTile(ATileGridInterface* OtherTile, const ERelativePosition TilePosition);
	virtual void RemoveTileNeighbor(ERelativePosition TilePosition);
	virtual ATileGridInterface* GetNeighbor(const uint8 RelativePosition) const;
	virtual ATileGridInterface* GetNeighbor(const ERelativePosition RelativePosition) const;
	virtual TMap<ERelativePosition, ATileGridInterface*> GetNeighbors() const;

	virtual void SetActive(const bool InActive);
	virtual void AddNeighborPreview(const ERelativePosition RelativePosition) PURE_VIRTUAL(
		ATile::AddNeighborPreview())

	virtual void RemoveNeighborPreview() const PURE_VIRTUAL(ATile::RemoveNeighborPreview())

	//Pathfinding
	virtual TArray<const ATileGridInterface*> ResolvePath(const IPathfindingNode* TargetBuilding) const PURE_VIRTUAL(ATile::ResolvePath(), return {};)
protected:
	virtual void HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition ConnectionPosition) PURE_VIRTUAL(ATile::HandleConnectionLogic())

	TStaticArray<ATileGridInterface*, 6> AdjacentTiles;
	float TemporalFlow;

	bool Active;
private:
	TMap<TObjectPtr<ATileGridInterface>, TArray<TObjectPtr<ATileGridInterface>>> PathfindingCache;

};
