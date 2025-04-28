#include "Construction/Buildings/ConstructionSite.h"

#include "DataStructures/ZipContainer.h"
#include "AssetsInterface/AssetDatabase.h"
#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "BuildingAssets/BuildingData.h"
#include "GridHex.h"

AConstructionSite::AConstructionSite()
{
	RootComponent = CreateDefaultSubobject<UStaticMeshComponent>("RootComponent");
}

void AConstructionSite::Init(const TArray<ABuildingTile*>& InOwnTiles, const ABuildingStub* InBuildingStub, UCity* InCity)
{
	OwnTiles = InOwnTiles;
	BuildingData = Cast<UBuildingData>(InBuildingStub->GetConstructableData());
	City = InCity;
	const auto [InBuildingMesh, InRotation] = InBuildingStub->GetFinalMeshAndRotation();
	BuildingMesh = InBuildingMesh;
	SetActorRotation(InRotation);

	const auto ConstructionSiteMesh = UAssetDatabase::GetConstructionSiteMesh(EConstructableType::GoldMine);
	Cast<UStaticMeshComponent>(RootComponent)->SetStaticMesh(ConstructionSiteMesh);
}

void AConstructionSite::StoreHexes(const TArray<AGridHex*>& InHexes)
{
	Hexes = InHexes;
}

UUIData* AConstructionSite::GetInfo()
{
	const auto ConstructionSiteInfo = NewObject<UConstructionSiteInfo>();
	ConstructionSiteInfo->Name = "Unknown ConstructionSite";
	ConstructionSiteInfo->Description = "No Description provided";
	ConstructionSiteInfo->RemainingTime = 100;

	ConstructionSiteInfo->BindDelegates(this, TArray{"Destroy", "PlaceBuilding"});
	return ConstructionSiteInfo;
}

TArray<ATile*> AConstructionSite::GetTiles() const
{ //TODO temporary solution
	auto InterfaceArray = TArray<ATile*>();
	for (auto Tile : OwnTiles)
	{
		InterfaceArray.Add(Tile);
	}
	return InterfaceArray;
}

void AConstructionSite::Destroy()
{
	//TODO IMplement
}

void AConstructionSite::PlaceBuilding()
{
	const auto CurrentBuilding = FBuildingFactory::PlaceBuilding(BuildingData, Hexes, {}, City, TopRight); //TODO Center and Facing Direction
	auto BuildingTiles = CurrentBuilding->GetTiles();

	for (auto [GridSquare, BuildingTile] : TZipContainer(Hexes, BuildingTiles))
	{
		GridSquare->RemoveTile();
		GridSquare->PlaceTile(BuildingTile);
	}

	for (auto [BuildingTile, ConstructionSiteTile] : TZipContainer(BuildingTiles, OwnTiles))
	{
		for(auto [Position, Neighbor] : ConstructionSiteTile->GetNeighbors())
		{
			BuildingTile->ConnectToTile(Neighbor, Position);
		}
	}

	CurrentBuilding->Start();

	Destroy();
}

//ConstructionSiteInfo

UConstructionSiteInfo::UConstructionSiteInfo()
{
}
