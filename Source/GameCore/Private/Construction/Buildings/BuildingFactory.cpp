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
#include "Construction/TileSystem/WallTile.h"
#include "DataStructures/ZipContainer.h"
#include "CoreLogic/City/City.h"


AConstructableStub* UBuildingFactory::CreateStub(const EConstructableType ConstructableType, const FVector& Position)
{
	const auto ConstructableData = UAssetDatabase::GetConstructableData(ConstructableType);
	checkf(ConstructableData, TEXT("ConstructableData invalid"))

	const auto TargetClass = ConstructableType == EConstructableType::Road ? ARoadStub::StaticClass() : ABuildingStub::StaticClass();
	const auto ConstructableStub = GetWorld()->SpawnActor<AConstructableStub>(TargetClass, Position, FRotator::ZeroRotator);

	ConstructableStub->Init(ConstructableData);


	return ConstructableStub;
}

ARoadTile* UBuildingFactory::CreateRoad(const ARoadStub* StubToUseAsBase, UCity* CorrespondingCity)
{ //TODO Place Road instead of create road
	CurrentCenter = StubToUseAsBase->GetActorLocation();

	ARoadTile* RoadTile = GetWorld()->SpawnActor<ARoadTile>(CurrentCenter, FRotator::ZeroRotator);
	RoadTile->SetActorRotation(StubToUseAsBase->GetActorRotation()); //TODO
	RoadTile->Init(StubToUseAsBase);

	return RoadTile;
}

ABuilding* UBuildingFactory::PlaceBuilding(const UBuildingData* BuildingData, TArray<AGridHex*>& Hexes, const FVector& Center,
                                            UCity* CorrespondingCity, const ERelativePosition FacingDirection)
{
	const auto BuildingTileDataArray = BuildingData->Tiles;
	const TSubclassOf<ABuilding> BuildingSubClass = GetBuildingSubClass(BuildingData->ConstructableType);
	CurrentCenter = Center;
	CurrentFacingDirection = FacingDirection;

	ABuilding* Building = GetWorld()->SpawnActor<ABuilding>(BuildingSubClass, CurrentCenter, FRotator::ZeroRotator); //TODO Add rotation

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
	const auto ClockTowerData = Cast<UBuildingData>(UAssetDatabase::GetConstructableData(EConstructableType::ClockTower));
	auto City = NewObject<UCity>();
	auto ClockTower = PlaceBuilding(ClockTowerData, Hexes, Center, City, TopRight);
	City->Init(Cast<AClockTower>(ClockTower));

	return {Cast<AClockTower>(ClockTower), City}; //TODO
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

FResourcePackage UBuildingFactory::GetBuildingCost(const EConstructableType BuildingType)
{
	const auto Cost = UAssetDatabase::GetConstructableData(BuildingType)->Cost;
	return FResourcePackage(); //TODO Implement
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

TSubclassOf<ABuilding> UBuildingFactory::GetBuildingSubClass(const EConstructableType Building)
{
	const TSubclassOf<ABuilding> Subclass = ABuilding::StaticClass();
	switch (Building)
	{
	case EConstructableType::GoldMine: break; // TODO Instead of subclass storage just return immediately
	case EConstructableType::RowHouse: break;
	case EConstructableType::NotImplementedYet: break;
	default: ;
	}
	return Subclass;
}
