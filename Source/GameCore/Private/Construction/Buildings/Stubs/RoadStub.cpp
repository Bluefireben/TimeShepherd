#include "Construction/Buildings/Stubs/RoadStub.h"

#include "AssetsInterface/AssetDatabase.h"
#include "GridHex.h"
#include "BuildingAssets/RoadData.h"
#include "Construction/TileSystem/RoadTile.h"
#include "Construction/Util/ConstructionUtility.h"

ARoadStub::ARoadStub()
{
	NeighborConnectionsMap = 0;
	CurrentRoadType = ERoadType::Straight;
	CurrentRotationInDegrees = 0;
	//SelectCorrectMesh(); //TODO Check if required
}

void ARoadStub::Init(UConstructableData* InConstructableData)
{
	Super::Init(InConstructableData);
	RoadData = Cast<URoadData>(InConstructableData);
}

FResourcePackage ARoadStub::GetCost() const
{
	return FResourcePackage();
}

UStaticMesh* ARoadStub::GetFinalMesh() const
{
	return RoadData->RoadTypeFinalMeshes[CurrentRoadType];
}

TArray<AGridHex*> ARoadStub::GetInvalidHexes(const TArray<AGridHex*>& Hexes) const
{
	checkf(Hexes.Num() == 1, TEXT("Invalid number of hexes provided for RoadStub"))
	auto InvalidHexes = TArray<AGridHex*>();
	if (false) //TODO
	{
		InvalidHexes.Add(Hexes[0]);
	}
	return InvalidHexes;
}

void ARoadStub::Rotate(const ERotationDirection RotationDirection)
{
	if (NeighborConnectionsMap == 0)
	{
		//If no adjacent Neighbors, simply rotate by 90 degrees
		RotateTilesInternal(90 * RotationDirection);
		return;
	}
	switch (CurrentRoadType)
	{
	case ERoadType::Straight:
		RotateTilesInternal(180);
		break;
	case ERoadType::AdjacentCurve:
		RotateTilesInternal(90 * RotationDirection);
		break;
	case ERoadType::AdjacentThreeWay: //TODO
		break;
	case ERoadType::AdjacentFourWay:
		break;
	case ERoadType::FiveWaySection:
		break;
	case ERoadType::SixWaySection:
		break;
	default: ;
	}
}

void ARoadStub::UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid)
{
	Super::UpdatePosition(Hexes, IsNewPositionValid);
	const auto Hex = Hexes[0];

	NeighborConnectionsMap = 0;
	for (const auto RelativePosition : TEnumRange<ERelativePosition>())
	{
		const auto NeighborTile = Hex->GetNeighborTile(RelativePosition);
		if (NeighborTile && NeighborTile->CanConnect(ARoadTile::StaticClass(), InvertPosition(RelativePosition)))
		{
			NeighborConnectionsMap |= 1 << RelativePosition;
			if (!IsNewPositionValid) continue;

			//TODO
			//ModifiedTilePreviews.Add(FModifiedTile(NeighborTile, {0, 0}, RelativePosition));
			NeighborTile->AddNeighborPreview(InvertPosition(RelativePosition));
		}
	}
	UpdateRoadType();
	ApplyMesh();
}

void ARoadStub::ConnectTiles(TArray<ATileGridInterface*>& ConstructableTiles)
{
	const auto RoadTile = ConstructableTiles[0];
	for (auto [NeighborTile, _, ConnectionPosition] : ModifiedTilePreviews)
	{
		RoadTile->ConnectToTile(NeighborTile, ConnectionPosition);
	}
}

EPositionInHex ARoadStub::GetCenterPositionType() const
{
	return EPositionInHex::Center;
}

void ARoadStub::UpdateRoadType()
{
	//TODO _
	auto [RoadType, Rotation, _] = FConstructionUtility::GetRoadTypeAndRotation(NeighborConnectionsMap, CurrentRotationInDegrees);
	CurrentRoadType = RoadType;
	CurrentRotationInDegrees = Rotation;
}

void ARoadStub::RotateTilesInternal(const int RotationAmount)
{
	(CurrentRotationInDegrees += RotationAmount) %= 360;
	StaticMeshComponent->SetWorldRotation(FRotator(0, CurrentRotationInDegrees, 0));
}

void ARoadStub::ApplyMesh() const
{
	StaticMeshComponent->SetStaticMesh(RoadData->RoadTypePreviewMeshes[CurrentRoadType]);
	StaticMeshComponent->SetWorldRotation(FRotator(0, CurrentRotationInDegrees, 0));
}
