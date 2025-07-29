#pragma once

#include "Engine/World.h"

#include "Resources/ResourceAmount.h"
#include "Enums/ConstructionEnums.h"
#include "Building.h"
#include "ConstructionSite.h"
#include "AssetsInterface/AssetDatabase.h"
#include "Stubs/RoadStub.h"
#include "Construction/TileSystem/RoadTile.h"
#include "Construction/Buildings/Stubs/BuildingStub.h"
#include "BuildingFactory.generated.h"
//TODO Move includes into cpp file
class ABuilding;
class ABuildingTile;
class UCity;

struct FBuildingBaseParams
{
	FBuildingBaseParams() = default;
	FBuildingBaseParams(const TArray<AGridHex*>& InHexes, const ERelativePosition InFacingDirection, UCity* InCorrespondingCity)
		: Hexes(InHexes), FacingDirection(InFacingDirection), CorrespondingCity(InCorrespondingCity) {}
	
	TArray<AGridHex*> Hexes;
	ERelativePosition FacingDirection;
	UCity* CorrespondingCity;
};

struct FBuildingParams : FBuildingBaseParams
{ ///TODO Order of initialization?, constructor?
	FBuildingParams(const TArray<AGridHex*>& InHexes, const FBuildingTiles& InBuildingTiles, const FVector& InCenter, const ERelativePosition InFacingDirection, UCity* InCorrespondingCity)
		: FBuildingBaseParams(InHexes, InFacingDirection, InCorrespondingCity), Center(InCenter), BuildingTiles(InBuildingTiles) {}
	
	FVector Center;
	FBuildingTiles BuildingTiles;
};

UCLASS()
class GAMECORE_API UBuildingFactory : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	ABuildingStub* CreateBuildingStub(const EBuildingType BuildingType, const FVector& Position) const;
	ARoadStub* CreateRoadStub(const uint8 Level, const FVector& Position) const;

	ARoadTile* PlaceRoad(uint8 RoadLevel, AGridHex* Hex, const FVector& Center, UCity* CorrespondingCity);
	AConstructionSite* PlaceConstructionSite(const ABuildingStub* StubToStore, const FBuildingBaseParams& BuildingParams);
	ABuilding* PlaceBuilding(const UBuildingData* BuildingData, const FBuildingParams& BuildingParams);
	TTuple<AClockTower*, UCity*> PlaceClockTower(const TArray<AGridHex*>& Hexes, const FVector& Center);

	UResourcePackage* GetRoadCost(const uint8 Level) const;
	UResourcePackage* GetBuildingCost(const EBuildingType BuildingType) const;

private:
	UPROPERTY()
	UAssetDatabase* AssetDatabase;

	//These exist to avoid unnecessary parameter passing, temporary storage for Building-Generation-Relevant properties
	FVector CurrentCenter = FVector();
	ERelativePosition CurrentFacingDirection = TopRight;

	FBuildingTiles GenerateBuildingTiles(const TArray<UTileData*>& TileArray) const;
};
