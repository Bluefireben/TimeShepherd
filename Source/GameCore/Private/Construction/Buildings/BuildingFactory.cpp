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


AConstructableStub* FBuildingFactory::CreateStub(const EConstructableType ConstructableType, UWorld* World, const FVector& Position)
{
	checkf(World, TEXT("World is nullptr"))

	AConstructableStub* ConstructableStub;

	if (ConstructableType == EConstructableType::Road)
	{
		checkf(false, TEXT("Nani"))
		ConstructableStub = World->SpawnActor<ARoadStub>(Position, FRotator::ZeroRotator);
	}
	else
	{
		const auto BuildingStub = World->SpawnActor<ABuildingStub>(Position, FRotator::ZeroRotator);
		const auto BuildingData = UAssetDatabase::GetBuildingData(ConstructableType);
		checkf(BuildingData, TEXT("BuildingData invalid"))

		BuildingStub->Init(BuildingData);
		ConstructableStub = BuildingStub;
	}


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

ABuilding* FBuildingFactory::CreateBuilding(const UBuildingData* BuildingData, const FRotatableTileDataArray& BuildingTileDataArray,
                                            const FVector& Location, UCity* CorrespondingCity)
{
	const TSubclassOf<ABuilding> BuildingSubClass = GetBuildingSubClass(BuildingData->ConstructableType);
	CurrentWorld = BuildingData->GetWorld();
	CurrentCenter = Location;

	ABuilding* Building = CurrentWorld->SpawnActor<ABuilding>(BuildingSubClass, CurrentCenter, FRotator::ZeroRotator);
	Building->Init(GenerateBuildingTileArray(BuildingTileDataArray), CorrespondingCity,
	               BuildingData->FinalTexture);
	return Building;
}

AConstructionSite* FBuildingFactory::CreateConstructionSite(ABuildingStub* StubToStore, UCity* CorrespondingCity)
{
	CurrentWorld = StubToStore->GetWorld();
	CurrentCenter = StubToStore->GetActorLocation();

	AConstructionSite* ConstructionSite = CurrentWorld->SpawnActor<AConstructionSite>(CurrentCenter, FRotator::ZeroRotator);
	ConstructionSite->Init(GenerateConstructionSiteTiles(StubToStore->GetTileDataArray()), StubToStore, CorrespondingCity);

	return ConstructionSite;
}

FResourcePackage FBuildingFactory::GetBuildingCost(const EConstructableType BuildingType)
{
	const auto Cost = UAssetDatabase::GetBuildingData(BuildingType)->Cost;
	return FResourcePackage(); //TODO Implement
}

TArray<ABuildingTile*> FBuildingFactory::GenerateConstructionSiteTiles(const FRotatableTileDataArray& TileArray)
{
	auto ConstructionSiteTiles = TArray<ABuildingTile*>();
	for (const auto RotatableTileData : TileArray) //TODO Shorten this somehow?
	{
		//Location is set when placing on Hexes
		ConstructionSiteTiles.Add(CurrentWorld->SpawnActor<ABuildingTile>(AEntryTile::StaticClass()));
	}
	//TODO Figure out what TileType to use
	//TODO Facing Direction
	return ConstructionSiteTiles;
}

TArray<ABuildingTile*> FBuildingFactory::GenerateBuildingTileArray(const FRotatableTileDataArray& TileArray)
{
	auto BuildingTiles = TArray<ABuildingTile*>();
	//TODO Implement
	//auto X = GenerateBuildingTile(TileArray[y][x], x - (DimX - 1) / 2.0f, y - (DimY - 1) / 2.0f);


	return BuildingTiles;
}

ABuildingTile* FBuildingFactory::GenerateBuildingTile(const FRotatableTileData& RotatableTileData, const float RelativeXPos,
                                                      const float RelativeYPos) //TODO Add a UObject Parent to group tiles
{
	const auto TileType = RotatableTileData.TileData->TileType;
	if (!TileType) return nullptr; //TODO Error msg
	auto TilePosition = CurrentCenter;

	const auto BuildingTile = CurrentWorld->SpawnActor<ABuildingTile>(TileType, TilePosition, FRotator::ZeroRotator);
	//TODO Facing Direction
	return BuildingTile;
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
