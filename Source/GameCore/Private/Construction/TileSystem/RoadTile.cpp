#include "Construction/TileSystem/RoadTile.h"

#include "Construction/TileSystem/EntryTile.h"
#include "Construction/Util/ConstructionUtility.h"
#include "AssetsInterface/AssetDatabase.h"
#include "CommonUtil/CustomLogs.h"

void ARoadTile::PerformDebug() const
{
	UE_LOG(LogTemp, Warning, TEXT("Neighbors at:"))
	for (int X = 0; X < 6; X++)
	{
		if (AdjacentTiles[X] == nullptr) continue;
		UE_LOG(LogTemp, Warning, TEXT("%d"), X)
	}
}

ARoadTile::ARoadTile()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComponent");
	MeshComponent->SetupAttachment(RootComponent);
	PreviewMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PreviewMeshComponent");
	PreviewMeshComponent->SetupAttachment(RootComponent);
	DebugComponent = CreateDefaultSubobject<UDebugComponent>("DebugComponent");
	DebugComponent->Init(MeshComponent);
	DebugComponent->OnPerformDebug.BindUObject(this, &ARoadTile::PerformDebug);
}

bool ARoadTile::CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, const ERelativePosition RelativePosition)
{
	UE_LOG(LogTemp, Warning, TEXT("Connection attempt at position: %s"), *GetActorLocation().ToString())
	UE_LOG(LogTemp, Warning, TEXT("Trying to connect to class: %s, at Relative Position: %d"), *OtherTileClass->GetName(), RelativePosition)
	return OtherTileClass == ARoadTile::StaticClass() || OtherTileClass == AEntryTile::StaticClass();
}

void ARoadTile::AddNeighborPreview(const ERelativePosition RelativePosition)
{
	auto NeighborMap = GetNeighbourConnectionsMap();
	NeighborMap |= 1 << RelativePosition;
	auto [PreviewRoadType, PreviewRotation, _] = FConstructionUtility::GetRoadTypeAndRotation( //TODO _
		NeighborMap, FMath::RoundToInt(GetActorRotation().Roll));

	const auto DisplayMesh = PreviewMeshes[PreviewRoadType];
	PreviewMeshComponent->SetStaticMesh(DisplayMesh);
	PreviewMeshComponent->SetWorldRotation(FRotator(0, PreviewRotation, 0));
	PreviewMeshComponent->SetVisibility(true);
}

void ARoadTile::HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition)
{
	auto [RoadType, Rotation, _] = FConstructionUtility::GetRoadTypeAndRotation(
		GetNeighbourConnectionsMap(), FMath::RoundToInt(GetActorRotation().Roll));
	const auto NewMesh = BaseMeshes[RoadType];
	MeshComponent->SetStaticMesh(NewMesh);
	SetActorRotation(FRotator(0, Rotation, 0));
}

void ARoadTile::Init(const TMap<ERoadType, UStaticMesh*>& InBaseMeshes, const TMap<ERoadType, UStaticMesh*>& InPreviewMeshes)
{
	BaseMeshes = InBaseMeshes;
	PreviewMeshes = InPreviewMeshes;
}

void ARoadTile::RemoveNeighborPreview() const
{
	PreviewMeshComponent->SetVisibility(false);
}

TArray<const ATileGridInterface*> ARoadTile::ResolvePath(const IPathfindingNode* TargetBuilding) const
{
	checkf(RoutingTable.Contains(TargetBuilding), TEXT("Target Building is not reachable from Tile"))
	auto RemainingPath = RoutingTable[TargetBuilding].Key->ResolvePath(TargetBuilding);
	RemainingPath.Push(this);
	return RemainingPath;
}

uint8 ARoadTile::GetNeighbourConnectionsMap()
{
	uint8 NeighborConnectionsMap = 0;
	for (int x = 0; x < 4; x++)
	{
		if (AdjacentTiles[x]) NeighborConnectionsMap |= 1 << x;
	}
	return NeighborConnectionsMap;
}
