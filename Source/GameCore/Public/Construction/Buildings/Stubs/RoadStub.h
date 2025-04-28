#pragma once
#include "ConstructableStub.h"
#include "Construction/Util/RotatableTileDataArray.h"
#include "Enums/Enums.h"
#include "Tile.h"
#include "Construction/Util/ConstructionUtility.h"
#include "RoadStub.generated.h"

class URoadData;

UCLASS()
class GAMECORE_API ARoadStub : public AConstructableStub
{
	GENERATED_BODY()

public:
	ARoadStub();

	virtual void Init(UConstructableData* InConstructableData) override;

	virtual FResourcePackage GetCost() const override;
	virtual UStaticMesh* GetFinalMesh() const override;
	virtual TArray<AGridHex*> GetInvalidHexes(const TArray<AGridHex*>& Hexes) const override;
	virtual void Rotate(ERotationDirection RotationDirection) override;
	virtual void UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid) override;
	virtual void ConnectTiles(TArray<ATile*>& ConstructableTiles) override;
	virtual EPositionInHex GetCenterPositionType() const override;

private:
	uint8 NeighborConnectionsMap; //Bits: TopRight = 0, count clockwise; 1 if road can connect, 0 if not
	ERoadType CurrentRoadType;
	int16 CurrentRotationInDegrees;

	UPROPERTY()
	URoadData* RoadData;

	void UpdateRoadType();
	void RotateTilesInternal(int RotationAmount);
	void ApplyMesh() const;
};
