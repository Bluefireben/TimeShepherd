// Fill out your copyright notice in the Description page of Project Settings.

#include "GridHex.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

#include "Tile.h"

AGridHex::AGridHex()
{
	TerrainType = ETerrainType::Grass;

	const ConstructorHelpers::FObjectFinder<UStaticMesh> ObjectFinder(TEXT("/Game/Assets/Models/SM_HexTile.SM_HexTile"));
	if (const auto AssetDirectory = ObjectFinder.Object)
	{
		const auto StaticMeshComponentPtr = GetStaticMeshComponent();
		StaticMeshComponentPtr->SetStaticMesh(AssetDirectory);
	}

	for(int x = 0; x < 6; x++)
	{
		Neighbors[x] = nullptr;
	}
	PrimaryActorTick.bCanEverTick = true;
}

void AGridHex::Init()
{
	GetStaticMeshComponent()->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Block);
}

void AGridHex::PlaceTile(ATile* NewTile)
{
	if (Tile) return; //TODO Debug LogError

	Tile = NewTile;
	//TODO Notify Tile about Affecting ClockTowers
}

void AGridHex::RemoveTile()
{
	if (!Tile) return;

	for (const auto Neighbor : Neighbors)
	{
		Neighbor->RemoveTileNeighbor(Tile);
	}
	Tile = nullptr;
}

void AGridHex::RemoveTileNeighbor(const ATile* OtherTile) const
{
	Tile->RemoveTileNeighbor(OtherTile);
}

// Called when the game starts
void AGridHex::BeginPlay()
{
	Super::BeginPlay();

	// ...
}

void AGridHex::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

TSubclassOf<ATile> AGridHex::GetTileClass() const
{
	return Tile ? Tile->StaticClass() : nullptr;
}

//TODO Deprecated
//AGridSquare* AGridSquare::GetNeighbor(const ERelativePosition RelativePosition) const
//{
//	return Neighbors[RelativePosition];
//}

AGridHex* AGridHex::GetNeighbor(const uint8 RelativePosition) const
{
	return Neighbors[RelativePosition];
}

ATile* AGridHex::GetNeighborTile(const ERelativePosition RelativePosition) const
{
	const AGridHex* Neighbor = Neighbors[RelativePosition];
	return Neighbor ? Neighbor->Tile : nullptr;
}

void AGridHex::ConnectWithHex(AGridHex* NewNeighbor, const ERelativePosition ItsRelativePosition)
{
	Neighbors[ItsRelativePosition] = NewNeighbor;
	NewNeighbor->Neighbors[(ItsRelativePosition + 3) % 6] = this;
}

bool AGridHex::AddAffectingClockTower(const FGuid ClockTowerGuid)
{
	AffectingClockTowers.Add(ClockTowerGuid);
	return AffectingClockTowers.Num() == 1;
}
