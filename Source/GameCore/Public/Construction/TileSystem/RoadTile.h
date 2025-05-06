#pragma once

#include "Construction/Buildings/ClockTower.h"
#include "Tile.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "Construction/Interfaces/AffectedByTime.h"
#include "RoadTile.generated.h"


UCLASS(HideDropdown)
class ARoadTile : public ATile, public IAffectedByTime
{ //TODO Rename to Road/Split into RoadTile and Road?
	GENERATED_BODY()

public:
	ARoadTile();

	//Overrides
	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Road; }
	virtual bool CanConnect(const TSubclassOf<ATile> OtherTileClass, ERelativePosition RelativePosition) override;
	virtual void AddNeighborPreview(ERelativePosition RelativePosition) override;
	virtual void RemoveNeighborPreview() const override;
	//Recursively returns the remaining (total as for the starting RoadTile) path to target building
	virtual TArray<const ATile*> ResolvePath(const IPathfindingNode* TargetBuilding) const override;

	void Init(const ARoadStub* RoadStubToUseAsBase);

private:
	virtual float GetTimeMultiplier() override;
	uint8 GetNeighbourConnectionsMap();
	UPROPERTY()
	TObjectPtr<AClockTower> CorrespondingClock;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	//TODO
	TMap<IPathfindingNode*, TTuple<ATile*, uint32>> RoutingTable; //Maps target to <NextTile, Distance>


	virtual void HandleConnectionLogic(ATile* OtherTile, ERelativePosition RelativePosition) override;
};
