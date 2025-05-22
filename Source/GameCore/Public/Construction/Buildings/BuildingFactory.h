#pragma once

#include "Engine/World.h"

#include "Resources/ResourceAmount.h"
#include "Enums/ConstructionEnums.h"
#include "Building.h"
#include "ConstructionSite.h"
#include "Stubs/RoadStub.h"
#include "Construction/TileSystem/RoadTile.h"
#include "BuildingFactory.generated.h"

class ABuilding;
class ABuildingStub;
class ABuildingTile;
class UCity;

UCLASS()
class GAMECORE_API UBuildingFactory : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	AConstructableStub* CreateStub(const EConstructableType ConstructableType, const FVector& Position);
	ARoadTile* CreateRoad(const ARoadStub* StubToUseAsBase, UCity* CorrespondingCity);
	AConstructionSite* PlaceConstructionSite(const ABuildingStub* StubToStore, TArray<AGridHex*> Hexes, ERelativePosition FacingDirection, UCity* CorrespondingCity);
	ABuilding* PlaceBuilding(const UBuildingData* BuildingData, TArray<AGridHex*>& Hexes, const FVector& Center, UCity* CorrespondingCity, ERelativePosition
	                                 FacingDirection);
	TTuple<AClockTower*, UCity*> PlaceClockTower(TArray<AGridHex*>& Hexes, const FVector& Center);

	FResourcePackage GetBuildingCost(const EConstructableType BuildingType);

	//TODO optional: add level or similar

private:
	//These exist to avoid unnecessary parameter passing, temporary storage for Building-Generation-Relevant properties
	FVector CurrentCenter = FVector();
	ERelativePosition CurrentFacingDirection = TopRight;

	TArray<ABuildingTile*> GenerateConstructionSiteTiles(const TArray<UTileData*>& TileArray) const;
	TArray<ABuildingTile*> GenerateBuildingTileArray(const TArray<UTileData*>& TileArray, ABuilding* Building) const;

	TSubclassOf<ABuilding> GetBuildingSubClass(const EConstructableType Building);
};
