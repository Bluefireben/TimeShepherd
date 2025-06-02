#pragma once

#include "Construction/Buildings/ClockTower.h"
#include "TileGridInterface.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "Interfaces/DebugComponent.h"
#include "RoadTile.generated.h"


UCLASS(HideDropdown)
class ARoadTile : public ATileGridInterface //TODO Selectable only for debug?
{
	//TODO Rename to Road/Split into RoadTile and Road?
	GENERATED_BODY()

public:
	ARoadTile();

	void PerformDebug() const;
	//Overrides
	FORCEINLINE virtual ETileType GetTileType() const override { return ETileType::Road; }
	virtual bool CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, ERelativePosition RelativePosition) override;
	virtual void AddNeighborPreview(ERelativePosition RelativePosition) override;
	virtual void RemoveNeighborPreview() const override;
	//Recursively returns the remaining (total as for the starting RoadTile) path to target building
	virtual TArray<const ATileGridInterface*> ResolvePath(const IPathfindingNode* TargetBuilding) const override;

	void Init(const TMap<ERoadType, UStaticMesh*>& InBaseMeshes, const TMap<ERoadType, UStaticMesh*>& InPreviewMeshes);

private:
	uint8 GetNeighbourConnectionsMap();
	UPROPERTY()
	TObjectPtr<AClockTower> CorrespondingClock;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY()
	TObjectPtr<UDebugComponent> DebugComponent;

	UPROPERTY()
	TMap<ERoadType, UStaticMesh*> BaseMeshes;
	UPROPERTY()
	TMap<ERoadType, UStaticMesh*> PreviewMeshes;

	bool Active;

	//TODO
	TMap<IPathfindingNode*, TTuple<ATileGridInterface*, uint32>> RoutingTable; //Maps target to <NextTile, Distance>


	virtual void HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition) override;
};
