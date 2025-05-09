// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Enums/PositionalEnums.h"
#include "Enums/ConstructionEnums.h"
#include "Tile.generated.h"

class IPathfindingNode;
class AGridHex;

UCLASS(Abstract)
class GRID_API ATile : public AActor
{
	GENERATED_BODY()

public:
	ATile();

	virtual bool CanConnect(const TSubclassOf<ATile> OtherTileClass, const ERelativePosition RelativePosition) PURE_VIRTUAL(
		ATile::CanConnect(), return false;)

	/**
	 * @param RelativePosition Where to test-insert the new neighbor
	 */
	virtual void AddNeighborPreview(const ERelativePosition RelativePosition) PURE_VIRTUAL(
		ATile::AddNeighborPreview())

	virtual void RemoveNeighborPreview() const PURE_VIRTUAL(ATile::RemoveNeighborPreview())

	/**
	 * Connects this tile to OtherTile, takes care of BOTH directions
	 * @param OtherTile
	 * @param RelativePosition Where to insert the new neighbor
	 */
	void ConnectToTile(ATile* OtherTile, ERelativePosition RelativePosition);

	virtual ETileType GetTileType() const PURE_VIRTUAL(ATile::GetTileType(), return ETileType::NotImplementedYet;);

	void RemoveTileNeighbor(ERelativePosition TilePosition);
	ATile* GetNeighbor(const uint8 RelativePosition) const;
	ATile* GetNeighbor(const ERelativePosition RelativePosition) const;
	TMap<ERelativePosition, ATile*> GetNeighbors() const;

	//Pathfinding
	virtual TArray<const ATile*> ResolvePath(const IPathfindingNode* TargetBuilding) const PURE_VIRTUAL(ATile::ResolvePath(), return {};);

//DEPRECATED START
	bool VerifyPath(TArray<ATile*> Path);
	virtual uint16 GetRealPathLength(TArray<ATile*> Path);


	//Pathfinding Functions
	FORCEINLINE uint32 GetF() const { return G + H; }
	FORCEINLINE uint16 GetG() const { return G; }
	FORCEINLINE void SetG(const uint16 InG) { G = InG; }
	FORCEINLINE void SetH(const uint16 InH) { H = InH; }
	FORCEINLINE void SetPrevious(ATile* InPrevious) { Previous = InPrevious; }
	bool operator<(const ATile& Other) const { return G + H < Other.G + Other.H; }

	void GetPath(TArray<ATile*>& OutPath)
	{
		OutPath.Push(this);
		if (Previous) Previous->GetPath(OutPath);
	}

	void Flush(TArray<ATile*>& FlushedTiles);

	virtual float GetTraverseCost() const PURE_VIRTUAL(ATile::GetTraverseCost(), return -1;);

	TArray<ATile*> FindPath(const ATile* Target);

protected:

	//Pathfinding
	//Everything available for A*, if performing BFS we only need G and Previous
	uint16 G;
	uint16 H;

	UPROPERTY()
	TObjectPtr<ATile> Previous;

//DEPRECATED END

	TStaticArray<ATile*, 6> AdjacentTiles;

	virtual float GetTimeMultiplier() PURE_VIRTUAL(ATile::GetTimeMultiplier(), return 0;);

	virtual void HandleConnectionLogic(ATile* OtherTile, ERelativePosition ConnectionPosition) PURE_VIRTUAL(ATile::HandleConnectionLogic())

private:
	TMap<TObjectPtr<ATile>, TArray<TObjectPtr<ATile>>> PathfindingCache;
};
