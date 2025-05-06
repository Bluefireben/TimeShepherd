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

	ConstructionSiteInfo->BindFunctions(this, {{EUIFunctionType::Destroy, &AConstructionSite::Destroy},
	{EUIFunctionType::PlaceBuilding, &AConstructionSite::PlaceBuilding}});

	return ConstructionSiteInfo;
}

void AConstructionSite::Destroy()
{
	AActor::Destroy();
}

void AConstructionSite::Destroyed()
{
	//TODO IMplement
}

void AConstructionSite::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void AConstructionSite::PlaceBuilding()
{
	const auto CurrentBuilding = FBuildingFactory::PlaceBuilding(BuildingData, Hexes,
		Hexes[0]->GetNodeWorldPosition(BuildingData->CenterPositionType), City, FacingDirection);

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
	UIWindowType = EUIWindowType::ConstructionSite;
}
