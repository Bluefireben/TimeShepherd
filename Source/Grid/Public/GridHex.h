#pragma once
#include "CoreMinimal.h"
#include "Containers/StaticArray.h"
#include "Engine/StaticMeshActor.h"

#include "Enums/ConstructionEnums.h"
#include "Interfaces/DebugComponent.h"
#include "GridHex.generated.h"


class AClockTower;
class ATileGridInterface;

UENUM()
enum class EPositionInHex : uint8
{
	Center,
	NorthCorner,
	NorthEastEdge,
	NorthEastCorner,
	EastEdge,
	SouthEastCorner,
	SouthEastEdge,
	SouthCorner,
	SouthWestEdge,
	SouthWestCorner,
	WestEdge,
	NorthWestCorner,
	NorthWestEdge,
	Uninitialized UMETA(Hidden)
};

ENUM_RANGE_BY_COUNT(EPositionInHex, EPositionInHex::Uninitialized)

UCLASS(ClassGroup=(Grid))
class GRID_API AGridHex : public AStaticMeshActor
{
	GENERATED_BODY()

public:
	static constexpr uint8 Height = 100;
	static constexpr float Width = Height * 0.866; //sqrt(3) / 2 in theory
	static constexpr float Apothem = Width / 2; //Radius of inner circle
	static constexpr float VerticalDistance = Height * 3.0f / 4.0f;
	static constexpr float ZCoordinate = 0;

	static constexpr int Size = 100;

	//Initialization
	AGridHex();
	virtual ~AGridHex() override = default;
	virtual void Init();

	//Construction
	void PlaceTile(ATileGridInterface* NewTile);
	void RemoveTile();
	virtual void SetTerrainType(const ETerrainType NewType) { TerrainType = NewType; }

	//Getters
	FORCEINLINE bool IsEmpty() const { return !Tile; }
	FORCEINLINE ETerrainType GetTerrainType() const { return TerrainType; }
	FORCEINLINE ATileGridInterface* GetTile() const { return Tile; }
	TSubclassOf<ATileGridInterface> GetTileClass() const;
	//AGridSquare* GetNeighbor(ERelativePosition RelativePosition) const; Deprecated
	AGridHex* GetNeighbor(const uint8 RelativePosition) const;
	ATileGridInterface* GetNeighborTile(ERelativePosition RelativePosition) const;

	FVector GetNodeWorldPosition(const EPositionInHex NodePosition) const;
	FVector GetNodeWorldPosition(const EPositionInHex NodePosition, const ERelativePosition ShiftedOriginPosition) const;

	//Adds the NewNeighbor to own Neighbors and adds itself to the NewNeighbor's Neighbors
	void ConnectWithHex(AGridHex* NewNeighbor, const ERelativePosition ItsRelativePosition);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

private:
	UPROPERTY()
	ATileGridInterface* Tile;
	UPROPERTY()
	ETerrainType TerrainType;
	TStaticArray<AGridHex*, 6> Neighbors;

	void RemoveTileNeighbor(ERelativePosition TilePosition) const;

	friend class UWorldGridSubsystem;

	//Debug
	UPROPERTY()
	UDebugComponent* DebugComponent;

	void PerformDebug();
};
