#pragma once
#include "PathfindingNode.h"
#include "Construction/Interfaces/AffectedByTime.h"
#include "Enums/PositionalEnums.h"
#include "Interfaces/ObjectSelection.h"
#include "ABuildingBase.generated.h"

class UCity;
class UBuildingData;
class ABuildingTile;

UCLASS(Abstract)
class ABuildingBase :  public AActor, public ISelectable, public IPathfindingNode, public IAffectedByTime
{
	GENERATED_BODY()
public:
	ABuildingBase();
	
	TArray<ABuildingTile*> GetTiles() const { return Tiles; }
	
protected:
	UPROPERTY()
	TArray<ABuildingTile*> Tiles;
	
	UPROPERTY()
	TObjectPtr<UCity> City;

	ERelativePosition FacingDirection; //TODO Init here?

	UPROPERTY()
	TObjectPtr<USelectionComponent> SelectionComponent;
	
	friend class ABuildingTile;
};
