#pragma once
#include "GridHex.h"
#include "PathfindingNode.h"
#include "Construction/Interfaces/TimeComponent.h"
#include "Enums/PositionalEnums.h"
#include "Interfaces/ObjectSelection.h"
#include "BuildingBase.generated.h"

class UCity;
class UBuildingData;
class ABuildingTile;

UCLASS(Abstract)
class GAMECORE_API ABuildingBase :  public AActor, public IPathfindingNode
{
	GENERATED_BODY()
public:
	ABuildingBase();
	virtual void InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity);

	TArray<ABuildingTile*> GetTiles() const { return Tiles; }
	TArray<AGridHex*> GetHexes() const { return Hexes; }
	UTimeComponent* GetAffectedByTimeComponent() const {return TimeComponent;}

	virtual UUIData* GetInfo() const PURE_VIRTUAL(ABuildingBase::GetInfo(), return nullptr;)
	virtual UUIData* GetInfoWithDebug() const;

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
	TObjectPtr<UTimeComponent> TimeComponent;

	friend class ABuildingTile;
};
