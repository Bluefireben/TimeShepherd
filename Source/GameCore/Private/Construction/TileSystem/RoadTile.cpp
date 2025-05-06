#include "Construction/TileSystem/RoadTile.h"

#include "Construction/TileSystem/EntryTile.h"
#include "Construction/Util/ConstructionUtility.h"
#include "AssetsInterface/AssetDatabase.h"
#include "CommonUtil/CustomLogs.h"

//Private Member functions

ARoadTile::ARoadTile()
{
	CreateDefaultSubobject<USceneComponent>("Root");
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComponent");
	PreviewMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PreviewMeshComponent");
}

bool ARoadTile::CanConnect(const TSubclassOf<ATile> OtherTileClass, const ERelativePosition RelativePosition)
{
	return OtherTileClass == ARoadTile::StaticClass() || OtherTileClass == AEntryTile::StaticClass();
}

void ARoadTile::AddNeighborPreview(const ERelativePosition RelativePosition)
{
	auto NeighborMap = GetNeighbourConnectionsMap();
	NeighborMap |= 1 << RelativePosition;
	auto [PreviewRoadType, PreviewRotation, _] = FConstructionUtility::GetRoadTypeAndRotation( //TODO _
		NeighborMap, FMath::RoundToInt(GetActorRotation().Roll));

	const auto DisplayMesh = UAssetDatabase::GetRoadTypeMesh(PreviewRoadType, EMeshType::Preview);
	PreviewMeshComponent->SetStaticMesh(DisplayMesh);
	PreviewMeshComponent->SetWorldRotation(FRotator(0, PreviewRotation, 0));
	PreviewMeshComponent->SetVisibility(true);
}

void ARoadTile::HandleConnectionLogic(ATile* OtherTile, ERelativePosition RelativePosition)
{
	//TODO _
	auto [RoadType, Rotation, _] = FConstructionUtility::GetRoadTypeAndRotation(
		GetNeighbourConnectionsMap(), FMath::RoundToInt(GetActorRotation().Roll));
	const auto NewMesh = UAssetDatabase::GetRoadTypeMesh(RoadType, EMeshType::Final);
	MeshComponent->SetStaticMesh(NewMesh);
	SetActorRotation(FRotator(0, Rotation, 0));
}

void ARoadTile::Init(const ARoadStub* RoadStubToUseAsBase)
{
	const auto [RoadMesh, Rotation] = RoadStubToUseAsBase->GetFinalMeshAndRotation();
	MeshComponent->SetStaticMesh(RoadMesh);
	SetActorRotation(Rotation);
}

void ARoadTile::RemoveNeighborPreview() const
{
	PreviewMeshComponent->SetVisibility(false);
}

TArray<const ATile*> ARoadTile::ResolvePath(const IPathfindingNode* TargetBuilding) const
{
	checkf(RoutingTable.Contains(TargetBuilding), TEXT("Target Building is not reachable from Tile"))
	auto RemainingPath = RoutingTable[TargetBuilding].Key->ResolvePath(TargetBuilding);
	RemainingPath.Push(this);
	return RemainingPath;
}

float ARoadTile::GetTimeMultiplier()
{
	return SpeedOfTime;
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
