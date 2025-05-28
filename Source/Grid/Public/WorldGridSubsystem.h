#pragma once
#include "GridHex.h"
#include "Engine/StaticMeshActor.h"
#include "Enums/ConstructionEnums.h"
#include "WorldGridSubsystem.generated.h"

class AGridHex;

struct GRID_API FHexGridArea
{
	FHexGridArea(AStaticMeshActor* InGridAreaRoot, const FIntVector2& InCenterIndex);

	uint32 Radius;
	FIntVector2 CenterIndex;
	AGridHex* CenterHex;
	TMap<FIntVector2, AGridHex*> Hexes;
	AStaticMeshActor* GridAreaRoot;

	AGridHex* operator[](const TArray<ERelativePosition>& DirectionsFromCenter) const;
}; //TODO Set TempCenter for easier access

namespace WorldConstants
{
	static constexpr uint8 DefaultRadius = 15;
	static constexpr int32 WorldWidth = 1024, WorldHeight = 1024; //TODO Set and figure out where to put
	static constexpr int32 FirstRowCoordinates = -15 * AGridHex::Height * 3/4, FirstColumnCoordinates = -15 * AGridHex::Width; //TODO Just half Width/Height? (Set to -40 for debugging
}

UCLASS()
class GRID_API UWorldGridSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	//Overrides
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	FHexGridArea GenerateGridArea(FIntVector2 CenterIndex, const uint32 Radius = WorldConstants::DefaultRadius);
	AStaticMeshActor* GenerateGridAreaRoot(const FVector& Position);
	AGridHex* SpawnHex(AActor* Parent, const FVector& Position, const ETerrainType TerrainType);
	//TODO Check for closeby Hexes
	void SpawnHexes(FHexGridArea& HexGridArea, const uint32 Radius = WorldConstants::DefaultRadius);
	//TODO Check for closeby Hexes
	void IncreaseRadius(FHexGridArea& HexGridArea, const uint32 RadiusIncrease);

private:
	UPROPERTY()
	UWorld* WorldContext;

	TArray<FIntVector2> GetMapIndicesOfArea(const FIntVector2& CenterMapIndex, int32 Radius);
	///
	/// @param Index The Index to get neighbors to
	/// @return An Array of indices starting with the top-right neighbor's index, going clockwise. Invalid indices are returned as -1.
	TArray<FIntVector2> GetNeighborIndices(const FIntVector2& Index);
	///
	/// @param MapIndex Index on Terrainmap
	/// @return WordLocation of indexed hex if hex is buildable, otherwise null.
	TOptional<FVector> GetWorldPosFromIndex(const FIntVector2 MapIndex);
};
