#pragma once
#include "GridHex.h"
#include "PathfindingNode.h"
#include "Construction/Interfaces/TimeComponent.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "Enums/PositionalEnums.h"
#include "Interfaces/ObjectSelection.h"
#include "BuildingBase.generated.h"

class UCity;
class UBuildingData;

USTRUCT()
struct GAMECORE_API FBuildingTiles
{
	GENERATED_BODY()
	
	FBuildingTiles() = default;
	explicit FBuildingTiles(const TArray<ABuildingTile*>& InBuildingTiles);

	UPROPERTY()
	TArray<ABuildingTile*> BuildingTiles;
	UPROPERTY()
	ABuildingTile* EntryTile;


	ABuildingTile* operator[] (const uint8 Index) const;
	ABuildingTile*& operator[] (const uint8 Index);

	FORCEINLINE TArray<ABuildingTile*>::RangedForIteratorType begin() { return BuildingTiles.begin(); }
	FORCEINLINE TArray<ABuildingTile*>::RangedForIteratorType end() { return BuildingTiles.end(); }
	FORCEINLINE TArray<ABuildingTile*>::RangedForConstIteratorType begin() const { return BuildingTiles.begin(); }
	FORCEINLINE TArray<ABuildingTile*>::RangedForConstIteratorType end() const { return BuildingTiles.end(); }
	FORCEINLINE int32 Num() const {return BuildingTiles.Num();}
	FORCEINLINE bool IsEmpty() const {return BuildingTiles.IsEmpty();}
};

UCLASS(Abstract)
class GAMECORE_API ABuildingBase :  public AActor, public IPathfindingNode
{
	GENERATED_BODY()
public:
	ABuildingBase();
	virtual void InitBase(const FBuildingTiles& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity);

	FBuildingTiles GetTiles() const { return Tiles; }
	TArray<AGridHex*> GetHexes() const { return Hexes; }
	UTimeComponent* GetAffectedByTimeComponent() const {return TimeComponent;}

	virtual UUIData* GetInterface() PURE_VIRTUAL(ABuildingBase::GetInterface(), return nullptr;)
	
	virtual UUIData* GetInfoWithDebug();

protected:
	UPROPERTY()
	FBuildingTiles Tiles;

	UPROPERTY()
	TArray<AGridHex*> Hexes;

	UPROPERTY()
	TObjectPtr<UCity> City;

	ERelativePosition FacingDirection; //TODO Not required?

	UPROPERTY()
	TObjectPtr<USelectionComponent> SelectionComponent;
	UPROPERTY()
	TObjectPtr<UTimeComponent> TimeComponent;
};
