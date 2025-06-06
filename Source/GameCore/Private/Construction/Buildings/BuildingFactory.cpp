#include "Construction/Buildings/BuildingFactory.h"

#include "AssetsInterface/AssetDatabase.h"
#include "Construction/Buildings/Building.h"
#include "Construction/Buildings/Stubs/BuildingStub.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "BuildingAssets/BuildingData.h"
#include "Construction/TileSystem/EntryTile.h"
#include "Construction/TileSystem/InputTile.h"
#include "Construction/TileSystem/RoadTile.h"
#include "GridHex.h"
#include "BuildingAssets/RoadData.h"
#include "Construction/TileSystem/WallTile.h"
#include "DataStructures/ZipContainer.h"
#include "CoreLogic/City/City.h"


void UBuildingFactory::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	if (const auto GameInstance = GetWorld()->GetGameInstance())
	{
		AssetDatabase = GameInstance->GetSubsystem<UAssetDatabase>();
	}
}

ABuildingStub* UBuildingFactory::CreateBuildingStub(const EBuildingType BuildingType, const FVector& Position) const
{
	const auto ConstructableData = AssetDatabase->GetBuildingData(BuildingType);
	checkf(ConstructableData, TEXT("ConstructableData invalid"))
	checkf(GetWorld(), TEXT("World invalid"));

	const auto BuildingStub = GetWorld()->SpawnActor<ABuildingStub>(Position, FRotator::ZeroRotator);
	BuildingStub->Init(ConstructableData);

	return BuildingStub;
}

ARoadStub* UBuildingFactory::CreateRoadStub(const uint8 Level, const FVector& Position) const
{
	const auto RoadData = AssetDatabase->GetRoadData(Level);
	const auto RoadStub = GetWorld()->SpawnActor<ARoadStub>(Position, FRotator::ZeroRotator);
	RoadStub->Init(RoadData);
	return RoadStub;

}

ARoadTile* UBuildingFactory::PlaceRoad(const uint8 RoadLevel, AGridHex* Hex, const FVector& Center, UCity* CorrespondingCity)
{
	//TODO City
	CurrentCenter = Center;
	const auto RoadData = AssetDatabase->GetRoadData(RoadLevel);

	ARoadTile* RoadTile = GetWorld()->SpawnActor<ARoadTile>(CurrentCenter, FRotator::ZeroRotator);
	RoadTile->Init(RoadData->RoadTypeFinalMeshes, RoadData->RoadTypePreviewMeshes);
	Hex->PlaceTile(RoadTile);

	CorrespondingCity->RegisterRoad(RoadTile);
	return RoadTile;
}

ABuilding* UBuildingFactory::PlaceBuilding(const UBuildingData* BuildingData, TArray<AGridHex*>& Hexes, const FVector& Center,
                                            UCity* CorrespondingCity, const ERelativePosition FacingDirection)
{
	const auto BuildingTileDataArray = BuildingData->Tiles;
	CurrentCenter = Center;
	CurrentFacingDirection = FacingDirection;

	ABuilding* Building = GetWorld()->SpawnActor<ABuilding>(BuildingData->BuildingClass, CurrentCenter, FRotator::ZeroRotator); //TODO Add rotation

	const auto BuildingTiles = GenerateBuildingTileArray(BuildingTileDataArray, Building);

	for (auto [Hex, BuildingTile] : TZipContainer(Hexes, BuildingTiles))
	{
		BuildingTile->SetActorLocation(Hex->GetActorLocation()); //TODO Change Z Coordinate?
		Hex->PlaceTile(BuildingTile);
	}

	Building->InitBase(BuildingTiles, Hexes, CorrespondingCity);
	Building->Init(BuildingData->FinalMesh);

	Building->Start();
	return Building;
}

TTuple<AClockTower*, UCity*> UBuildingFactory::PlaceClockTower(TArray<AGridHex*>& Hexes, const FVector& Center)
{
	//TODO
	const auto ClockTowerData = AssetDatabase->GetBuildingData(EBuildingType::ClockTower);
	auto City = NewObject<UCity>();
	auto ClockTower = Cast<AClockTower>(
		PlaceBuilding(ClockTowerData, Hexes, Center, City, TopRight));
	City->Init(ClockTower);

	return {ClockTower, City}; //TODO
}

UResourcePackage* UBuildingFactory::GetRoadCost(const uint8 Level) const
{
	return {};
}

AConstructionSite* UBuildingFactory::PlaceConstructionSite(const ABuildingStub* StubToStore, TArray<AGridHex*> Hexes, const ERelativePosition FacingDirection, UCity* CorrespondingCity)
{
	CurrentCenter = StubToStore->GetActorLocation();
	CurrentFacingDirection = FacingDirection; //TODO Needed?

	//TODO Rotation
	const auto ConstructionSite = GetWorld()->SpawnActor<AConstructionSite>(CurrentCenter, FRotator::ZeroRotator);
	const auto ConstructionSiteTiles = GenerateConstructionSiteTiles(StubToStore->GetTileDataArray());
	const auto BuildingData = Cast<UBuildingData>(StubToStore->GetConstructableData());

	for (auto [Hex, ConstructionSiteTile] : TZipContainer(Hexes, ConstructionSiteTiles))
	{
		ConstructionSiteTile->SetActorLocation(Hex->GetActorLocation()); //TODO Change Z Coordinate?
		Hex->PlaceTile(ConstructionSiteTile);
	}
	ConstructionSite->InitBase(ConstructionSiteTiles, Hexes, CorrespondingCity);
	ConstructionSite->Init(BuildingData, FacingDirection);
	return ConstructionSite;
}

UResourcePackage* UBuildingFactory::GetBuildingCost(const EBuildingType BuildingType) const
{
	const auto Cost = AssetDatabase->GetBuildingData(BuildingType)->Cost;
	return NewObject<UResourcePackage>(); //TODO Implement
}

TArray<ABuildingTile*> UBuildingFactory::GenerateConstructionSiteTiles(const TArray<UTileData*>& TileArray) const
{
	auto ConstructionSiteTiles = TArray<ABuildingTile*>();
	for (const auto TileData : TileArray)
	{
		//Location is set when placing on Hexes
		const auto TileType = TileData->TileType; //TODO Make ConstructionSite Tiles
		ConstructionSiteTiles.Add(GetWorld()->SpawnActor<ABuildingTile>(TileType));
	}
	return ConstructionSiteTiles;
}

TArray<ABuildingTile*> UBuildingFactory::GenerateBuildingTileArray(const TArray<UTileData*>& TileArray, ABuilding* Building) const
{
	auto BuildingTiles = TArray<ABuildingTile*>();

	for (const auto TileData : TileArray)
	{
		const auto TileType = TileData->TileType;
		const auto Tile = GetWorld()->SpawnActor<ABuildingTile>(TileType);
		checkf(Tile, TEXT("Failed to spawn tile: %s"), *TileType->GetName());
		Tile->Init(TileData, Building);
		BuildingTiles.Add(Tile);
	}

	return BuildingTiles;
}
