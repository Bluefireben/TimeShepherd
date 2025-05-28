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

	const auto AreaCenterIndex = FIntVector2(20, 20);
	const auto WorldGridSubsystem = GetWorld()->GetSubsystem<UWorldGridSubsystem>();
	ensureMsgf(WorldGridSubsystem, TEXT("Subsystem is null"));
	const auto HexGridArea = WorldGridSubsystem->GenerateGridArea(AreaCenterIndex);

	const auto BuildingData = UAssetDatabase::GetConstructableData(EConstructableType::GoldMine);
	//Assumes Top is CenterPos, 2+1, Bottom Tile is Center
	auto BuildingAHexes = FConstructionUtility::ResolveGraphOnGrid(HexGridArea[Left * 4], BuildingData->Tiles);
	auto BuildingBHexes = FConstructionUtility::ResolveGraphOnGrid(HexGridArea[Right * 4], BuildingData->Tiles);

	auto ClockTowerHexes = GetClockTowerHexes(HexGridArea);
	const auto ClockTowerTuple = BuildingFactory->PlaceClockTower(ClockTowerHexes, ClockTowerHexes[0]->GetActorLocation());
	City = ClockTowerTuple.Value;
	checkf(City, TEXT("Invalid City"))
	GetWorld()->GetSubsystem<UConstructionManager>()->SetCity(City); //TODO Cleaner

	const auto BuildingA = PlaceBuilding(EConstructableType::GoldMine, BuildingAHexes[0]->GetNodeWorldPosition(EPositionInHex::NorthCorner), BuildingAHexes);
	const auto BuildingB = PlaceBuilding(EConstructableType::GoldMine, BuildingBHexes[0]->GetNodeWorldPosition(EPositionInHex::NorthCorner), BuildingBHexes);

	auto RoadData = Cast<URoadData>(UAssetDatabase::GetConstructableData(EConstructableType::Road));
	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 3], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 2], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Left * 1], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 1], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 2], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 3], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 4], RoadData);
	PlaceRoad(HexGridArea[TopLeft * 2 + Right * 5], RoadData);
}

void USetup::PreSetup()
{
}

ABuilding* USetup::PlaceBuilding(const EConstructableType ConstructableType, const FVector& MeshCenter, TArray<AGridHex*>& Hexes)
{
	const auto BuildingData = Cast<UBuildingData>(UAssetDatabase::GetConstructableData(ConstructableType));
	const auto Building = BuildingFactory->PlaceBuilding(BuildingData, Hexes, MeshCenter, City, TopRight);
	return Building;
}

ARoadTile* USetup::PlaceRoad(AGridHex* TargetHex, URoadData* RoadData) const
{
	const auto RoadStub = GetWorld()->SpawnActor<ARoadStub>(TargetHex->GetActorLocation(), FRotator::ZeroRotator);
	RoadStub->Init(RoadData);
	RoadStub->UpdatePosition(TArray{TargetHex}, true);
	auto Road = BuildingFactory->CreateRoad(RoadStub, City);
	RoadStub->Destroy();
	return Road;
}

FVector USetup::CalculateCenter(const TArray<AGridHex*>& Hexes)
{
	auto Sum = FVector::ZeroVector;
	for (const auto Hex : Hexes)
	{
		Sum += Hex->GetActorLocation();
	}
	return Sum / Hexes.Num();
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
