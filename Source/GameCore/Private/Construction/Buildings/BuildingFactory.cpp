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


AConstructableStub* FBuildingFactory::CreateStub(const EConstructableType ConstructableType, UWorld* World, const FVector& Position)
{
	checkf(World, TEXT("World is nullptr"))

	const auto ConstructableData = UAssetDatabase::GetConstructableData(ConstructableType);
	checkf(ConstructableData, TEXT("ConstructableData invalid"))

	const auto TargetClass = ConstructableType == EConstructableType::Road ? ARoadStub::StaticClass() : ABuildingStub::StaticClass();
	const auto ConstructableStub = World->SpawnActor<AConstructableStub>(TargetClass, Position, FRotator::ZeroRotator);

	ConstructableStub->Init(ConstructableData);


	return ConstructableStub;
}

ARoadTile* FBuildingFactory::CreateRoad(const ARoadStub* StubToUseAsBase, UCity* CorrespondingCity)
{
	CurrentWorld = StubToUseAsBase->GetWorld();
	CurrentCenter = StubToUseAsBase->GetActorLocation();

	ARoadTile* RoadTile = CurrentWorld->SpawnActor<ARoadTile>(CurrentCenter, FRotator::ZeroRotator);
	RoadTile->SetActorRotation(StubToUseAsBase->GetActorRotation());
	RoadTile->Init(StubToUseAsBase);

	return RoadTile;
}

ABuilding* FBuildingFactory::PlaceBuilding(const UBuildingData* BuildingData, TArray<AGridHex*>& Hexes, const FVector& Center,
                                            UCity* CorrespondingCity, const ERelativePosition FacingDirection)
{
	const auto BuildingTileDataArray = BuildingData->Tiles;
	const TSubclassOf<ABuilding> BuildingSubClass = GetBuildingSubClass(BuildingData->ConstructableType);
	CurrentWorld = CorrespondingCity->GetWorld();
	CurrentCenter = Center;
	CurrentFacingDirection = FacingDirection;

	ABuilding* Building = CurrentWorld->SpawnActor<ABuilding>(BuildingSubClass, CurrentCenter, FRotator::ZeroRotator); //TODO Add rotation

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

AConstructionSite* FBuildingFactory::PlaceConstructionSite(const ABuildingStub* StubToStore, TArray<AGridHex*> Hexes, const ERelativePosition FacingDirection, UCity* CorrespondingCity)
{
	CurrentWorld = CorrespondingCity->GetWorld();
	CurrentCenter = StubToStore->GetActorLocation();
	CurrentFacingDirection = FacingDirection; //TODO Needed?

	//TODO Rotation
	const auto ConstructionSite = CurrentWorld->SpawnActor<AConstructionSite>(CurrentCenter, FRotator::ZeroRotator);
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

FResourcePackage FBuildingFactory::GetBuildingCost(const EConstructableType BuildingType)
{
	const auto Cost = UAssetDatabase::GetConstructableData(BuildingType)->Cost;
	return FResourcePackage(); //TODO Implement
}

TArray<ABuildingTile*> FBuildingFactory::GenerateConstructionSiteTiles(const TArray<UTileData*>& TileArray)
{
	auto ConstructionSiteTiles = TArray<ABuildingTile*>();
	for (const auto TileData : TileArray)
	{
		//Location is set when placing on Hexes
		const auto TileType = TileData->TileType; //TODO Make ConstructionSite Tiles
		ConstructionSiteTiles.Add(CurrentWorld->SpawnActor<ABuildingTile>(TileType));
	}
	return ConstructionSiteTiles;
}

TArray<ABuildingTile*> FBuildingFactory::GenerateBuildingTileArray(const TArray<UTileData*>& TileArray, ABuilding* Building)
{
	auto BuildingTiles = TArray<ABuildingTile*>();

	for (const auto TileData : TileArray)
	{
		const auto TileType = TileData->TileType;
		const auto Tile = CurrentWorld->SpawnActor<ABuildingTile>(TileType);
		checkf(Tile, TEXT("Failed to spawn tile: %s"), *TileType->GetName());
		Tile->Init(TileData, Building);
		BuildingTiles.Add(Tile);
	}

	return BuildingTiles;
}

TSubclassOf<ABuilding> FBuildingFactory::GetBuildingSubClass(const EConstructableType Building)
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
