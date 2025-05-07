// Fill out your copyright notice in the Description page of Project Settings.

#include "Construction/Buildings/Stubs/BuildingStub.h"

#include "DataStructures/ZipContainer.h"
#include "BuildingAssets/BuildingData.h"
#include "BuildingAssets/TileData.h"
#include "GridHex.h"
#include "Components/StaticMeshComponent.h"

ABuildingStub::ABuildingStub(): FacingDirection()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ABuildingStub::Init(UConstructableData* InConstructableData)
{
	Super::Init(InConstructableData);
	const auto BuildingData = Cast<UBuildingData>(InConstructableData);
	TileDataArray = BuildingData->Tiles;
	StaticMeshComponent->SetStaticMesh(BuildingData->PreviewMesh);
	CenterPositionType = InConstructableData->CenterPositionType;
	FacingDirection = TopRight; //TODO Custom Facing directions on certain buildings?
}

EConstructableType ABuildingStub::GetBuildingType() const
{
	if (!ConstructableData) return EConstructableType::Uninitialized;
	return Cast<UBuildingData>(ConstructableData)->ConstructableType; //TODO Store all properties locally to avoid repeated casts
}

void ABuildingStub::Rotate(const ERotationDirection RotationDirection)
{
	const auto RotationAmount = FConstructionUtility::GetRotationStep(ConstructableData->ConstructableType);
	FacingDirection = StaticCast<ERelativePosition>(FacingDirection +
			StaticCast<uint8>(RotationDirection * RotationAmount / 60) % 6); //TODO Design RotationAmount
	AddActorLocalRotation(FRotator(0, RotationAmount * RotationDirection, 0));
}

void ABuildingStub::UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid)
{
	Super::UpdatePosition(Hexes, IsNewPositionValid);
	HideAllConnections();

	for (auto [TileData, GridSquare, Index]
	     : TIndexedZipContainer(TileDataArray, Hexes))
	{
		if (!(TileData->OptionalTileDataFlags & HasConnection)) continue;

		const auto ConnectionPosition = Cast<UConnectionInformation>(TileData->OptionalTileData[HasConnection])->ConnectionPosition;
		const auto RotatedConnectionPosition = ConnectionPosition + FacingDirection;
		const auto NeighborTile = GridSquare->GetNeighborTile(RotatedConnectionPosition);

		if (NeighborTile && NeighborTile->CanConnect(TileData->TileType, InvertPosition(RotatedConnectionPosition)))
		{
			DisplayConnection(Index, GridSquare->GetActorLocation(), RotatedConnectionPosition);
			if (!IsNewPositionValid) continue;
			ModifiedTilePreviews.Add(FModifiedTile(NeighborTile, Index, RotatedConnectionPosition));
			NeighborTile->AddNeighborPreview(InvertPosition(RotatedConnectionPosition));
		}
	}
}
/* TODO Deprecated
void ABuildingStub::ConnectTiles(TArray<ATile*>& ConstructableTiles)
{
	for (const auto [NeighborTile, IndexAdjacentTo, ConnectionPosition] : ModifiedTilePreviews)
	{
		const auto TileAdjacentTo = ConstructableTiles[IndexAdjacentTo];
		TileAdjacentTo->ConnectToTile(NeighborTile, ConnectionPosition);
		NeighborTile->ConnectToTile(TileAdjacentTo, InvertPosition(ConnectionPosition));
	}
}
*/

FResourcePackage ABuildingStub::GetCost() const
{
	return FResourcePackage();
}

UStaticMesh* ABuildingStub::GetFinalMesh() const
{
	return Cast<UBuildingData>(ConstructableData)->FinalMesh;
}

TArray<AGridHex*> ABuildingStub::GetInvalidHexes(const TArray<AGridHex*>& Hexes) const
{
	checkf(!Hexes.IsEmpty(), TEXT("No Hexes to check provided"))

	checkf(TileDataArray.Num() == Hexes.Num(), TEXT("Building and number of provided Hexes have inconsistent sizes: "
												 "TileData - %d, Hexes - %d"), TileDataArray.Num(), Hexes.Num())

	TArray<AGridHex*> InvalidSquares;

	for (const auto [Hex, RotatableTileData] : TZipContainer(Hexes, TileDataArray))
	{
		if (!RotatableTileData->IsValidPlacement(Hex))
		{
			InvalidSquares.Add(Hex);
		}
	}
	return InvalidSquares;
}

EPositionInHex ABuildingStub::GetCenterPositionType() const
{
	return CenterPositionType;
}

void ABuildingStub::HideAllConnections()
{
	for (const auto [TileData, ConnectionComponent] : ConnectionComponents)
	{
		ConnectionComponent->SetVisibility(false);
	}
}

void ABuildingStub::DisplayConnection(const uint8 Index, const FVector& TileLocation, const ERelativePosition RelativePosition)
{
	const auto TileData = TileDataArray[Index];
	const auto CurConnectionComponent = ConnectionComponents[TileData];
	CurConnectionComponent->SetVisibility(true); //TODO ?
}

// Called every frame
void ABuildingStub::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
