#include "Setup.h"

#include "WorldGridSubsystem.h"
#include "AssetsInterface/AssetDatabase.h"
#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "BuildingAssets/BuildingData.h"

void FSetup::BasicSetup()
{
	const auto AreaCenterIndex = FIntVector2(500, 500);
	const auto WorldGridSubsystem = GEditor->GetWorld()->GetSubsystem<UWorldGridSubsystem>();
	auto HexGridArea = WorldGridSubsystem->GenerateGridArea(AreaCenterIndex);
	HexGridArea.Hexes[{1, 1}];
	auto BuildingAHexes = TArray<AGridHex*>
	{
		HexGridArea.Hexes[{1, 1}] //TODO
	};
	auto BuildingBHexes = TArray<AGridHex*>();
	const auto BuildingACenter = CalculateCenter(BuildingAHexes);
	const auto BuildingBCenter = CalculateCenter(BuildingBHexes);

	const auto BuildingA = PlaceBuilding(EConstructableType::GoldMine, BuildingACenter, BuildingAHexes);
	const auto BuildingB = PlaceBuilding(EConstructableType::GoldMine, BuildingBCenter, BuildingBHexes);

}

void FSetup::PreSetup()
{
	City = NewObject<UCity>();
}

ABuilding* FSetup::PlaceBuilding(const EConstructableType ConstructableType, const FVector& MeshCenter, TArray<AGridHex*>& Hexes)
{
	const auto BuildingData = Cast<UBuildingData>(UAssetDatabase::GetConstructableData(ConstructableType));
	const auto Building = FBuildingFactory::PlaceBuilding(BuildingData, Hexes, MeshCenter, City, TopRight);
	return Building;
}

ARoadTile* FSetup::PlaceRoad(AGridHex* TargetHex, URoadData* RoadData)
{
	const auto RoadStub = GEditor->GetWorld()->SpawnActor<ARoadStub>(TargetHex->GetActorLocation(), FRotator::ZeroRotator);
	RoadStub->Init(RoadData);
	RoadStub->UpdatePosition(TArray{TargetHex}, true);
	return FBuildingFactory::CreateRoad(RoadStub, City);
}

FVector FSetup::CalculateCenter(const TArray<AGridHex*>& Hexes)
{
	auto Sum = FVector::ZeroVector;
	for (const auto Hex : Hexes)
	{
		Sum += Hex->GetActorLocation();
	}
	return Sum / Hexes.Num();
}

void FSetup::SetCamera(const FVector& Position, const FRotator& Rotation)
{
	//TODO Implement
}
