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

class GAMECORE_API FBuildingFactory
{
public:
	static AConstructableStub* CreateStub(const EConstructableType ConstructableType, UWorld* World, const FVector& Position);
	static ARoadTile* CreateRoad(const ARoadStub* StubToUseAsBase, UCity* CorrespondingCity);
	static AConstructionSite* PlaceConstructionSite(const ABuildingStub* StubToStore, TArray<AGridHex*> Hexes, ERelativePosition FacingDirection, UCity* CorrespondingCity);
	static ABuilding* PlaceBuilding(const UBuildingData* BuildingData, TArray<AGridHex*>& Hexes, const FVector& Center, UCity* CorrespondingCity, ERelativePosition
	                                 FacingDirection);

	static FResourcePackage GetBuildingCost(const EConstructableType BuildingType);

	//TODO optional: add level or similar

private:
	//These exist to avoid unnecessary parameter passing, temporary storage for Building-Generation-Relevant properties
	inline static UWorld* CurrentWorld = nullptr;
	inline static FVector CurrentCenter = FVector();
	inline static ERelativePosition CurrentFacingDirection = TopRight;

	static TArray<ABuildingTile*> GenerateConstructionSiteTiles(const TArray<UTileData*>& TileArray);
	static TArray<ABuildingTile*> GenerateBuildingTileArray(const TArray<UTileData*>& TileArray, ABuilding* Building);

	static TSubclassOf<ABuilding> GetBuildingSubClass(const EConstructableType Building);
};
