#include "Construction/Buildings/ConstructionSite.h"

#include "DataStructures/ZipContainer.h"
#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "BuildingAssets/BuildingData.h"
#include "GridHex.h"

AConstructionSite::AConstructionSite()
{
}

void AConstructionSite::Init(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UBuildingData* InBuildingData,
                             UCity* InCity, const ERelativePosition InFacingDirection)
{
	SelectionComponent->Init(InBuildingData->ConstructionSiteMesh);
	Tiles = InTiles;
	Hexes = InHexes;
	BuildingData = InBuildingData;
	City = InCity;
	FacingDirection = InFacingDirection;
}

UUIData* AConstructionSite::GetInfo()
{
	const auto ConstructionSiteInfo = NewObject<UConstructionSiteInfo>();
	ConstructionSiteInfo->Name = "Unknown ConstructionSite";
	ConstructionSiteInfo->Description = "No Description provided";
	ConstructionSiteInfo->RemainingTime = 100;

	ConstructionSiteInfo->UIFunctions[EUIFunctionType::Destroy].BindUObject(this, &AConstructionSite::Destroy);
	ConstructionSiteInfo->UIFunctions[EUIFunctionType::PlaceBuilding].BindUObject( //TODO entry doesn't exist yet
		this, &AConstructionSite::PlaceBuilding);
	return ConstructionSiteInfo;
}

void AConstructionSite::Destroy()
{
	//TODO IMplement
}

void AConstructionSite::PlaceBuilding()
{
	const auto CurrentBuilding = FBuildingFactory::PlaceBuilding(BuildingData, Hexes,
		Tiles[0]->GetActorLocation(), City, TopRight);
	//TODO Center and Facing Direction

	for (auto [BuildingTile, ConstructionSiteTile] : TZipContainer
		(CurrentBuilding->GetTiles(), Tiles))
	{
		for (auto [Position, Neighbor] : ConstructionSiteTile->GetNeighbors())
		{
			BuildingTile->ConnectToTile(Neighbor, Position);
		}
	}

	Destroy();
}

//ConstructionSiteInfo

UConstructionSiteInfo::UConstructionSiteInfo()
{
}
