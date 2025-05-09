// Fill out your copyright notice in the Description page of Project Settings.

#include "GridHex.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

#include "Tile.h"
#include "CommonUtil/CustomLogs.h"

AGridHex::AGridHex()
{
	TerrainType = ETerrainType::Grass;

	const ConstructorHelpers::FObjectFinder<UStaticMesh>
		ObjectFinder(TEXT("/Game/Assets/Models/SM_HexTile.SM_HexTile")); //TODO Path constants
	if (const auto AssetDirectory = ObjectFinder.Object)
	{
		const auto StaticMeshComponentPtr = GetStaticMeshComponent();
		StaticMeshComponentPtr->SetStaticMesh(AssetDirectory);
	}

	for (const auto RelativePosition : TEnumRange<ERelativePosition>())
	{
		Neighbors[RelativePosition] = nullptr;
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
	for (const auto RelativePosition : TEnumRange<ERelativePosition>())
	{
		const auto NeighborTile = GetNeighborTile(RelativePosition);
		if (!NeighborTile) continue;
		if (!Tile->CanConnect(NeighborTile->GetClass(), RelativePosition)) continue;
		Tile->ConnectToTile(NeighborTile, RelativePosition); //TODO Shorten doubleconnect?
		NeighborTile->ConnectToTile(NeighborTile, InvertPosition(RelativePosition));
	}

	//TODO Notify Tile about Affecting ClockTowers
}

void AGridHex::RemoveTile()
{
	if (!Tile) return; //TODO Error 

	for (const auto [NeighborPosition, NeighborPtr] : Tile->GetNeighbors())
	{ //TODO This belongs in tile and not here
		NeighborPtr->RemoveTileNeighbor(InvertPosition(NeighborPosition));
	}
	Tile = nullptr;
}

void AGridHex::RemoveTileNeighbor(const ERelativePosition TilePosition) const
{
	Tile->RemoveTileNeighbor(TilePosition); //TODO Tile pointer invalid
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

FVector AGridHex::GetNodeWorldPosition(const EPositionInHex NodePosition) const
{
	constexpr float Radius = Height / 2; //Equal to Side-length in regular hexagon
	constexpr float HalfRadius = Radius / 2;
	constexpr float EdgeCenterXDiff = Radius * 3 / 4;
	constexpr float EdgeCenterYDiff = Apothem / 2;
	auto NodePos = GetActorLocation(); //Start at center

	switch (NodePosition)
	{
	case EPositionInHex::Center:
		break;
	case EPositionInHex::NorthCorner: NodePos.X += Radius;
		break;
	case EPositionInHex::NorthEastEdge: NodePos.X += EdgeCenterXDiff;
		NodePos.Y += EdgeCenterYDiff;
		break;
	case EPositionInHex::NorthEastCorner: NodePos.X += HalfRadius;
		NodePos.Y += Apothem;
		break;
	case EPositionInHex::EastEdge: NodePos.Y += EdgeCenterYDiff;
		break;
	case EPositionInHex::SouthEastCorner: NodePos.X -= HalfRadius;
		NodePos.Y += Apothem;
		break;
	case EPositionInHex::SouthEastEdge: NodePos.X -= EdgeCenterXDiff;
		NodePos.Y += EdgeCenterYDiff;
		break;
	case EPositionInHex::SouthCorner: NodePos.X -= Radius;
		break;
	case EPositionInHex::SouthWestEdge: NodePos.X -= EdgeCenterXDiff;
		NodePos.Y -= EdgeCenterYDiff;
		break;
	case EPositionInHex::SouthWestCorner: NodePos.X -= HalfRadius;
		NodePos.Y -= Apothem;
		break;
	case EPositionInHex::WestEdge: NodePos.Y -= EdgeCenterYDiff;
		break;
	case EPositionInHex::NorthWestCorner: NodePos.X += HalfRadius;
		NodePos.Y -= Apothem;
		break;
	case EPositionInHex::NorthWestEdge: NodePos.X += EdgeCenterXDiff;
		NodePos.Y -= EdgeCenterYDiff;
		break; //TODO LogError
	default: LOG(LogCycleConstruction, Warning, "Enum-Argument NodePosition out of bounds in GetNodePosition");
	}

	return NodePos;
}

FVector AGridHex::GetNodeWorldPosition(const EPositionInHex NodePosition,
                                       const ERelativePosition ShiftedOriginPosition) const
{
	auto WorldPosition = GetNodeWorldPosition(NodePosition);
	switch (ShiftedOriginPosition)
	{
	case TopRight:
		WorldPosition.X += Height * 3 / 4;
		WorldPosition.Y += Width / 2;
		break;
	case Right:
		WorldPosition.Y += Width;
		break;
	case BottomRight:
		WorldPosition.X -= Height * 3 / 4;
		WorldPosition.Y += Width / 2;
		break;
	case BottomLeft:
		WorldPosition.X -= Height * 3 / 4;
		WorldPosition.Y -= Width / 2;
		break;
	case Left:
		WorldPosition.Y -= Width;
		break;
	case TopLeft:
		WorldPosition.X += Height * 3 / 4;
		WorldPosition.Y -= Width / 2;
		break;
	default: ;
	}
	return WorldPosition;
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
