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

	const auto BuildingData = AssetDatabase->GetBuildingData(EBuildingType::GoldMine);
	//Assumes Top is CenterPos, 2+1, Bottom Tile is Center
	auto BuildingAHexes = FConstructionUtility::ResolveGraphOnGrid(HexGridArea[Left * 4], BuildingData->Tiles);
	auto BuildingBHexes = FConstructionUtility::ResolveGraphOnGrid(HexGridArea[Right * 4], BuildingData->Tiles);

	auto ClockTowerHexes = GetClockTowerHexes(HexGridArea);
	const auto ClockTowerTuple = BuildingFactory->PlaceClockTower(ClockTowerHexes,
	                                                              ClockTowerHexes[0]->GetActorLocation());
	City = ClockTowerTuple.Value;
	checkf(City, TEXT("Invalid City"))
	GetWorld()->GetSubsystem<UConstructionManager>()->SetCity(City); //TODO Cleaner

	const auto ResourceStorageData = AssetDatabase->GetBuildingData(EBuildingType::ResourceStorage);

	const auto BuildingA = PlaceBuilding(ResourceStorageData,
	                                     BuildingAHexes[0]->GetNodeWorldPosition(EPositionInHex::NorthCorner),
	                                     BuildingAHexes);
	const auto BuildingB = PlaceBuilding(ResourceStorageData,
	                                     BuildingBHexes[0]->GetNodeWorldPosition(EPositionInHex::NorthCorner),
	                                     BuildingBHexes);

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

ABuilding* USetup::PlaceBuilding(const UBuildingData* BuildingData, const FVector& MeshCenter,
                                 const TArray<AGridHex*>& Hexes) const
{
	const auto BuildingParams = FBuildingParams(
		Hexes,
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
