#include "Testing/Setup.h"

#include "WorldGridSubsystem.h"
#include "AssetsInterface/AssetDatabase.h"
#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "Construction/Buildings/ClockTower.h"
#include "Construction/ConstructionManager.h"
#include "BuildingAssets/BuildingData.h"

void USetup::BasicSetup()
{
	BuildingFactory = GetWorld()->GetSubsystem<UBuildingFactory>();
	const auto AssetDatabase = GetWorld()->GetGameInstance()->GetSubsystem<UAssetDatabase>();

	const auto AreaCenterIndex = FIntVector2(20, 20);
	const auto WorldGridSubsystem = GetWorld()->GetSubsystem<UWorldGridSubsystem>();
	ensureMsgf(WorldGridSubsystem, TEXT("Subsystem is null"));
	const auto HexGridArea = WorldGridSubsystem->GenerateGridArea(AreaCenterIndex);

	const auto StorageData = AssetDatabase->GetBuildingData(EBuildingType::ResourceStorage);
	const auto WorkBuildingData = AssetDatabase->GetBuildingData(EBuildingType::GoldMine);

	auto ClockTowerHexes = GetClockTowerHexes(HexGridArea);
	const auto ClockTowerTuple = BuildingFactory->PlaceClockTower(ClockTowerHexes,
	                                                              ClockTowerHexes[0]->GetActorLocation());
	City = ClockTowerTuple.Value;
	checkf(City, TEXT("Invalid City"))
	GetWorld()->GetSubsystem<UConstructionManager>()->SetCity(City); //TODO Cleaner

	const auto BuildingA = PlaceBuilding(StorageData, HexGridArea[Left * 4]);
	const auto BuildingB = PlaceBuilding(WorkBuildingData, HexGridArea[Right * 4]);

	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 3], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 2], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 1], 0);
	PlaceRoad(HexGridArea[TopLeft * 2], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 1], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 2], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 3], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 4], 0);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 5], 0);
}

void USetup::PreSetup()
{
}

ABuilding* USetup::PlaceBuilding(const UBuildingData* BuildingData,
                                 AGridHex* CenterHex) const
{
	const auto BuildingHexes = FConstructionUtility::ResolveGraphOnGrid(CenterHex, BuildingData->Tiles);
	const auto MeshCenter = BuildingHexes[0]->GetNodeWorldPosition(BuildingData->CenterPositionType);
	const auto BuildingParams = FBuildingParams(
		BuildingHexes,
		{},
		MeshCenter,
		TopRight,
		City
	);
	const auto Building = BuildingFactory->PlaceBuilding(BuildingData, BuildingParams);
	City->RegisterBuilding(Building);
	return Building;
}

ARoadTile* USetup::PlaceRoad(AGridHex* TargetHex, const uint8 RoadLevel) const
{
	const auto Road = BuildingFactory->PlaceRoad(RoadLevel, TargetHex, TargetHex->GetActorLocation(), City);
	City->RegisterRoad(Road);
	return Road;
}

void USetup::SetCamera(const FVector& Position, const FRotator& Rotation)
{
	//TODO Implement
}

TArray<AGridHex*> USetup::GetClockTowerHexes(const FHexGridArea& Hexes)
{
	return {
		Hexes[{}],
		Hexes[{TopRight}],
		Hexes[{Right}],
		Hexes[{BottomRight}],
		Hexes[{BottomLeft}],
		Hexes[{Left}],
		Hexes[{TopLeft}]
	};
}
