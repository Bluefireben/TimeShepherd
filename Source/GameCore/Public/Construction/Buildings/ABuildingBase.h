#pragma once
#include "GridHex.h"
#include "PathfindingNode.h"
#include "Construction/Interfaces/TimeComponent.h"
#include "Enums/PositionalEnums.h"
#include "Interfaces/ObjectSelection.h"
#include "ABuildingBase.generated.h"

class UCity;
class UBuildingData;
class ABuildingTile;

UCLASS(Abstract)
class ABuildingBase :  public AActor, public ISelectable, public IPathfindingNode
{
	GENERATED_BODY()
public:
	ABuildingBase();
	void InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity);

	TArray<ABuildingTile*> GetTiles() const { return Tiles; }
	TArray<AGridHex*> GetHexes() const { return Hexes; }
	UTimeComponent* GetAffectedByTimeComponent() const {return AffectedByTimeComponent;}

protected:
	UPROPERTY()
	TArray<ABuildingTile*> Tiles;

	UPROPERTY()
	TArray<AGridHex*> Hexes;

	UPROPERTY()
	TObjectPtr<UCity> City;

	ERelativePosition FacingDirection; //TODO Init here?

	UPROPERTY()
	TObjectPtr<USelectionComponent> SelectionComponent;
	UPROPERTY()
	TObjectPtr<UTimeComponent> AffectedByTimeComponent;

	friend class ABuildingTile;
};
