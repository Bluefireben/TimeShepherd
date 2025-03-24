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
	TileDataArray = FRotatableTileDataArray(BuildingData->Tiles);
	StaticMeshComponent->SetStaticMesh(BuildingData->PreviewTexture);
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
			StaticCast<uint8>(RotationDirection * RotationAmount / 60) % 6);
	AddActorLocalRotation(FRotator(0, RotationAmount * RotationDirection, 0));
}

void ABuildingStub::UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid)
{
	Super::UpdatePosition(Hexes, IsNewPositionValid);
	HideAllConnections();

	for (auto [RotatableTileData, GridSquare, Index]
	     : TIndexedZipContainer(TileDataArray.GetArray(), Hexes))
	{
		const auto TileData = RotatableTileData.TileData;
		if (!(TileData->OptionalTileDataFlags & HasConnection)) continue;

		const auto ConnectionPosition = Cast<UConnectionInformation>(TileData->OptionalTileData[HasConnection])->ConnectionPosition;
		const auto RotatedConnectionPosition = StaticCast<ERelativePosition>((ConnectionPosition + FacingDirection) % 6);
		const auto NeighborTile = GridSquare->GetNeighborTile(RotatedConnectionPosition);

		if (NeighborTile && NeighborTile->CanConnect(RotatableTileData.TileData->TileType, InvertPosition(RotatedConnectionPosition)))
		{
			DisplayConnection(Index, GridSquare->GetActorLocation(), RotatedConnectionPosition);
			if (!IsNewPositionValid) continue;
			ModifiedTilePreviews.Add(FModifiedTile(NeighborTile, Index, RotatedConnectionPosition));
			NeighborTile->AddNeighborPreview(InvertPosition(RotatedConnectionPosition));
		}
	}
}

void ABuildingStub::ConnectTiles(TArray<ATile*>& ConstructableTiles)
{
	for (const auto [NeighborTile, IndexAdjacentTo, ConnectionPosition] : ModifiedTilePreviews)
	{
		const auto TileAdjacentTo = ConstructableTiles[IndexAdjacentTo];
		TileAdjacentTo->ConnectToTile(NeighborTile, ConnectionPosition);
		NeighborTile->ConnectToTile(TileAdjacentTo, InvertPosition(ConnectionPosition));
	}
}

FResourcePackage ABuildingStub::GetCost() const
{
	return FResourcePackage();
}

UStaticMesh* ABuildingStub::GetFinalMesh() const
{
	return Cast<UBuildingData>(ConstructableData)->FinalTexture;
}

TArray<AGridHex*> ABuildingStub::GetInvalidHexes(const TArray<AGridHex*>& Hexes) const
{
	checkf(!Hexes.IsEmpty(), TEXT("No Hexes to check provided"))

	checkf(TileDataArray.Num() == Hexes.Num(), TEXT("Building and number of provided Hexes have inconsistent sizes: "
												 "TileData - %d, Hexes - %d"), TileDataArray.Num(), Hexes.Num())

	TArray<AGridHex*> InvalidSquares;

	for (const auto [Hex, RotatableTileData] : TZipContainer(Hexes, TileDataArray))
	{
		if (!RotatableTileData.TileData->IsValidPlacement(Hex))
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
	const auto RotatableTileData = TileDataArray[Index];
	const auto CurConnectionComponent = ConnectionComponents[RotatableTileData.TileData];
	CurConnectionComponent->SetVisibility(true); //TODO ?
}

// Called every frame
void ABuildingStub::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
