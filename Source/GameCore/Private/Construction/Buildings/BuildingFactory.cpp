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
#include "DataStructures/ZipContainer.h"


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
	CurrentWorld = BuildingData->GetWorld();
	CurrentCenter = Center;
	CurrentFacingDirection = FacingDirection;

	const auto BuildingTiles = GenerateBuildingTileArray(BuildingTileDataArray);

	for (auto [Hex, BuildingTile] : TZipContainer(Hexes, BuildingTiles))
	{
		BuildingTile->SetActorLocation(Hex->GetActorLocation()); //TODO Change Z Coordinate?
		Hex->PlaceTile(BuildingTile);
	}

	ABuilding* Building = CurrentWorld->SpawnActor<ABuilding>(BuildingSubClass, CurrentCenter, FRotator::ZeroRotator); //TODO Add rotation
	Building->Init(BuildingTiles, CorrespondingCity, BuildingData->FinalTexture);
	return Building;
}

AConstructionSite* FBuildingFactory::PlaceConstructionSite(ABuildingStub* StubToStore, TArray<AGridHex*> Hexes, const ERelativePosition FacingDirection, UCity* CorrespondingCity)
{
	CurrentWorld = StubToStore->GetWorld();
	CurrentCenter = StubToStore->GetActorLocation();
	CurrentFacingDirection = FacingDirection; //TODO Needed?

	const auto Tiles = StubToStore->GetTileDataArray();
	const auto ConstructionSiteTiles = GenerateConstructionSiteTiles(StubToStore->GetTileDataArray());

	AConstructionSite* ConstructionSite = CurrentWorld->SpawnActor<AConstructionSite>(CurrentCenter, FRotator::ZeroRotator);
	ConstructionSite->Init(ConstructionSiteTiles, StubToStore, CorrespondingCity);

	for (auto [GridSquare, BuildingTile] : TZipContainer(Hexes, ConstructionSiteTiles))
	{
		BuildingTile->SetActorLocation(GridSquare->GetActorLocation()); //TODO Change Z Coordinate?
		GridSquare->PlaceTile(BuildingTile);
	}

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
	for (const auto TileData : TileArray) //TODO Shorten this somehow?
	{
		//Location is set when placing on Hexes
		ConstructionSiteTiles.Add(CurrentWorld->SpawnActor<ABuildingTile>(AEntryTile::StaticClass()));
	}
	return ConstructionSiteTiles;
}

TArray<ABuildingTile*> FBuildingFactory::GenerateBuildingTileArray(const TArray<UTileData*>& TileArray)
{
	auto BuildingTiles = TArray<ABuildingTile*>();

	for (const auto TileData : TileArray)
	{
		const auto TileType = TileData->TileType;
		BuildingTiles.Add(CurrentWorld->SpawnActor<ABuildingTile>(TileType));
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
