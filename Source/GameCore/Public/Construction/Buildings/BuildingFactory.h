#pragma once

#include "Engine/World.h"

#include "Construction/Util/RotatableTileDataArray.h"
#include "Resources/ResourceAmount.h"
#include "Enums/ConstructionEnums.h"
#include "Building.h"
#include "ConstructionSite.h"
#include "Stubs/RoadStub.h"
#include "Construction/TileSystem/RoadTile.h"

class ABuilding;
class ABuildingStub;
class ABuildingTile;
class UCity;

class FBuildingFactory
{
public:
	static AConstructableStub* CreateStub(const EConstructableType ConstructableType, UWorld* World, const FVector& Position);
	static ARoadTile* CreateRoad(const ARoadStub* StubToUseAsBase, UCity* CorrespondingCity);
	static AConstructionSite* CreateConstructionSite(ABuildingStub* StubToStore, UCity* CorrespondingCity);
	static ABuilding* CreateBuilding(const UBuildingData* BuildingData, const FRotatableTileDataArray& BuildingTileDataArray,
	                                 const FVector& Location, UCity* CorrespondingCity);

	static FResourcePackage GetBuildingCost(const EConstructableType BuildingType);

	//TODO optional: add level or similar

private:
	//These exist to avoid unnecessary parameter passing, temporary storage for Building-Generation-Relevant properties
	inline static UWorld* CurrentWorld = nullptr;
	inline static FVector CurrentCenter = FVector();

	static TArray<ABuildingTile*> GenerateConstructionSiteTiles(const FRotatableTileDataArray& TileArray);
	static TArray<ABuildingTile*> GenerateBuildingTileArray(const FRotatableTileDataArray& TileArray);
	static ABuildingTile* GenerateBuildingTile(const FRotatableTileData& RotatableTileData, const float RelativeXPos,
	                                           const float RelativeYPos);

	static TSubclassOf<ABuilding> GetBuildingSubClass(const EConstructableType Building);
};
