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

ARoadTile* UBuildingFactory::PlaceRoad(const uint8 RoadLevel, AGridHex* Hex, const FVector& Center,
                                       UCity* CorrespondingCity)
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

ABuilding* UBuildingFactory::PlaceBuilding(const UBuildingData* BuildingData, const FBuildingParams& BuildingParams)
{
	//TODO Make param struct wrapper?
	auto BuildingTiles = BuildingParams.BuildingTiles;
	if (BuildingTiles.IsEmpty()) //Not building from ConstructionSite
	{
		const auto BuildingTileDataArray = BuildingData->Tiles;
		BuildingTiles = GenerateBuildingTiles(BuildingTileDataArray);
	}

	CurrentCenter = BuildingParams.Center;
	CurrentFacingDirection = BuildingParams.FacingDirection;

	ABuilding* Building = GetWorld()->SpawnActor<ABuilding>(BuildingData->BuildingClass, CurrentCenter,
	                                                        FRotator::ZeroRotator); //TODO Add rotation

	Building->InitBase(BuildingTiles, BuildingParams.Hexes, BuildingParams.CorrespondingCity);
	Building->Init(BuildingData->FinalMesh);

	Building->Start();
	return Building;
}

TTuple<AClockTower*, UCity*> UBuildingFactory::PlaceClockTower(const TArray<AGridHex*>& Hexes, const FVector& Center)
{
	//TODO
	const auto ClockTowerData = AssetDatabase->GetBuildingData(EBuildingType::ClockTower);
	auto City = NewObject<UCity>();
	const auto BuildingParams = FBuildingParams (
		Hexes,
		{},
		Center,
		TopRight, //TODO?
		City
		);
	auto ClockTower = Cast<AClockTower>(
		PlaceBuilding(ClockTowerData, BuildingParams));
	City->Init(ClockTower);

	return {ClockTower, City}; //TODO
}

UResourcePackage* UBuildingFactory::GetRoadCost(const uint8 Level) const
{
	return {};
}

AConstructionSite* UBuildingFactory::PlaceConstructionSite(const ABuildingStub* StubToStore, const FBuildingBaseParams& BuildingParams)
{
	CurrentCenter = StubToStore->GetActorLocation();
	CurrentFacingDirection = BuildingParams.FacingDirection;

	//TODO Rotation
	const auto ConstructionSite = GetWorld()->SpawnActor<AConstructionSite>(CurrentCenter, FRotator::ZeroRotator);
	const auto BuildingTiles = GenerateBuildingTiles(StubToStore->GetTileDataArray());
	const auto BuildingData = Cast<UBuildingData>(StubToStore->GetConstructableData());

	for (auto [Hex, ConstructionSiteTile] : TZipContainer(BuildingParams.Hexes, BuildingTiles))
	{
		ConstructionSiteTile->SetActorLocation(Hex->GetActorLocation()); //TODO Change Z Coordinate?
		Hex->PlaceTile(ConstructionSiteTile);
	}
	ConstructionSite->InitBase(BuildingTiles, BuildingParams.Hexes, BuildingParams.CorrespondingCity);
	ConstructionSite->Init(BuildingData, BuildingParams.FacingDirection);
	return ConstructionSite;
}

UResourcePackage* UBuildingFactory::GetBuildingCost(const EBuildingType BuildingType) const
{
	const auto Cost = AssetDatabase->GetBuildingData(BuildingType)->Cost;
	return NewObject<UResourcePackage>(); //TODO Implement
}

FBuildingTiles UBuildingFactory::GenerateBuildingTiles(const TArray<UTileData*>& TileArray) const
{
	auto BuildingTiles = TArray<ABuildingTile*>();
	for (const auto TileData : TileArray)
	{
		//Location is set when placing on Hexes
		const auto TileType = TileData->TileType;
		const auto BuildingTile = GetWorld()->SpawnActor<ABuildingTile>(TileType);
		BuildingTile->Init(TileData, CurrentFacingDirection);
		BuildingTiles.Add(BuildingTile);
	}
	return FBuildingTiles(BuildingTiles);
}
