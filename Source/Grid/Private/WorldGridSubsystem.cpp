// Fill out your copyright notice in the Description page of Project Settings.

#include "WorldGridSubsystem.h"

#include "Engine/World.h"
#include "Enums/PositionalEnums.h"

#include "GridHex.h"
#include "WorldTerrainMap.h"
#include "CommonUtil/CustomLogs.h"

FHexGridArea::FHexGridArea(AStaticMeshActor* InGridAreaRoot, const FIntVector2& InCenterIndex)
{
	GridAreaRoot = InGridAreaRoot;
	CenterIndex = InCenterIndex;
	Radius = 0;
	CenterHex = nullptr;
}

AGridHex* FHexGridArea::operator[](const TArray<ERelativePosition>& DirectionsFromCenter) const
{
	auto CurHex = CenterHex;
	for (const auto Direction : DirectionsFromCenter)
	{
		CurHex = CurHex->GetNeighbor(Direction);
	}
	return CurHex;
}

void UWorldGridSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	WorldContext = &InWorld;
}

FHexGridArea UWorldGridSubsystem::GenerateGridArea(const FIntVector2 CenterIndex, const uint32 Radius)
{
	const auto OptionalCenterPos = GetWorldPosFromIndex(CenterIndex);
	checkf(OptionalCenterPos, TEXT("Creating grid with hex-less center"))
	const auto CenterPos = OptionalCenterPos.GetValue();

	const auto AreaRoot = GenerateGridAreaRoot(CenterPos);

	auto HexGridArea = FHexGridArea(AreaRoot, CenterIndex);
	SpawnHexes(HexGridArea, Radius);

	return HexGridArea;
}

AStaticMeshActor* UWorldGridSubsystem::GenerateGridAreaRoot(const FVector& Position)
{
	auto SpawnParams = FActorSpawnParameters();
	SpawnParams.Name = MakeUniqueObjectName(nullptr, AActor::StaticClass(), "GridAreaRoot");
	checkf(WorldContext, TEXT("No World Context when creating root"))
	return WorldContext->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Position, FRotator::ZeroRotator, SpawnParams);
}

AGridHex* UWorldGridSubsystem::SpawnHex(AActor* Parent, const FVector& Position, const ETerrainType TerrainType)
{
	const auto GridHex = WorldContext->SpawnActor<AGridHex>(Position, FRotator::ZeroRotator);
	GridHex->AttachToActor(Parent, FAttachmentTransformRules(EAttachmentRule::KeepWorld, false));
	GridHex->SetTerrainType(TerrainType);
	GridHex->Init(); //TODO Try to avoid?
	return GridHex;
}

void UWorldGridSubsystem::SpawnHexes(FHexGridArea& HexGridArea, const uint32 Radius)
{
	//TODO Store Area Center Indices and Sizes, to avoid collisions
	const auto AreaRoot = HexGridArea.GridAreaRoot;
	for (const auto Index : GetMapIndicesOfArea(HexGridArea.CenterIndex, Radius))
	{
		const auto CurOptionalPosition = GetWorldPosFromIndex(Index);
		if(!CurOptionalPosition) continue; //Area out of bounds or simply blocked spaces (obstacle or similar)
		auto CurHex = SpawnHex(AreaRoot, CurOptionalPosition.GetValue(), FWorldTerrainMap::GetTerrainType(Index));
		HexGridArea.Hexes.Add(Index, CurHex);
		const auto NeighborIndices = GetNeighborIndices(Index);
		for (const auto RelativePosition : TEnumRange<ERelativePosition>())
		{
			const auto NeighborIndex = NeighborIndices[RelativePosition];
			if (HexGridArea.Hexes.Contains(NeighborIndex))
			{
				CurHex->ConnectWithHex(HexGridArea.Hexes[NeighborIndex], RelativePosition);
			}
		}
		if (Index == HexGridArea.CenterIndex)
		{
			HexGridArea.CenterHex = CurHex;
		}
	}
}

void UWorldGridSubsystem::IncreaseRadius(FHexGridArea& HexGridArea, const uint32 RadiusIncrease)
{
	//TODO Store Area Center Indices and Sizes, so merge is possible
	const auto OldHexes = HexGridArea.Hexes;
	const auto NewHexes = TMap<FIntVector2, AGridHex*>();
	const auto AreaRoot = HexGridArea.GridAreaRoot;
	const auto CenterPos = AreaRoot->GetActorLocation();

	for (const auto Index : GetMapIndicesOfArea(HexGridArea.CenterIndex, HexGridArea.Radius + RadiusIncrease))
	{
		AGridHex* CurHex;
		if(OldHexes.Contains(Index))
		{
			CurHex = OldHexes[Index];
		}
		else
		{
			const auto CurOptionalPosition = GetWorldPosFromIndex(Index);
			if(!CurOptionalPosition) continue; //Area out of bounds or simply blocked spaces (obstacle or similar)
			CurHex = SpawnHex(AreaRoot, CurOptionalPosition.GetValue(), FWorldTerrainMap::GetTerrainType(Index));
		}
		HexGridArea.Hexes.Add(Index, CurHex);
		const auto NeighborIndices = GetNeighborIndices(Index);
		for (const auto RelativePosition : TEnumRange<ERelativePosition>())
		{
			const auto NeighborIndex = NeighborIndices[RelativePosition];
			if (HexGridArea.Hexes.Contains(NeighborIndex))
			{
				CurHex->ConnectWithHex(HexGridArea.Hexes[NeighborIndex], RelativePosition);
			}
		}
	}

}

TArray<FIntVector2> UWorldGridSubsystem::GetMapIndicesOfArea(const FIntVector2& CenterMapIndex, const int32 Radius)
{
	auto MapIndices = TArray<FIntVector2>();
	const auto CenterRow = CenterMapIndex.Y;

	FIntVector2 TopLeftOffset = {0, 0};
	//Calculate Offset to TopLeft hex
	for (uint8 x = 0; x < Radius; x++)
	{
		if ((CenterRow + TopLeftOffset.X) % 2 == 0)
			TopLeftOffset.Y -= 1;
		TopLeftOffset.X += 1;
	}

	uint8 HexesInCurRow = Radius + 1; //Hexes in first row
	int32 RowStartIndex = TopLeftOffset.Y;

	//Acting as Cursor on HexGrid, Center + RowOffset + ColOffset -> CurHex
	for (int32 RowOffset = TopLeftOffset.X; RowOffset > TopLeftOffset.X - (2 * Radius + 1); RowOffset--) {
		for (int32 ColOffset = RowStartIndex; ColOffset < RowStartIndex + HexesInCurRow; ColOffset++)
		{
			if (CenterMapIndex.X + RowOffset >= WorldConstants::WorldHeight) continue; //Hex out of bounds to the top
			if (CenterMapIndex.Y + ColOffset >= WorldConstants::WorldWidth) continue; //Hex out of bounds to the right
			if (CenterMapIndex.X + RowOffset < 0) continue; //Hex out of bounds to the bottom
			if (CenterMapIndex.Y + ColOffset < 0) continue; //Hex out of bounds to the left

			MapIndices.Add(CenterMapIndex + FIntVector2(RowOffset, ColOffset));
		}
		if (RowOffset > 0 && (CenterMapIndex.X + RowOffset) % 2 == 0) //First half && only reduce the StartIndex every second row
			RowStartIndex -= 1;
		else if (RowOffset <= 0 && (CenterMapIndex.X + RowOffset) % 2 == 1) //Second half && only increase the StartIndex every second row
			RowStartIndex += 1;
		HexesInCurRow += RowOffset <= 0 ? -1 : 1; //Reduce HexNum if in second half, increase if in first
	}

	return MapIndices;
}

TArray<FIntVector2> UWorldGridSubsystem::GetNeighborIndices(const FIntVector2& Index)
{
	//TODO Check worldmap for valid indices
	//Odd rows are offset by half-width to the right. (i.e. index 1,3,5,...)
	TArray<FIntVector2> NeighborIndices;
	const auto IsOffset = Index.X % 2 == 1;
	NeighborIndices.Add({Index.X + 1, Index.Y + (IsOffset ? 1 : 0)}); //TopRight
	NeighborIndices.Add({Index.X, Index.Y + 1}); //Right
	NeighborIndices.Add({Index.X - 1, Index.Y + (IsOffset ? 1 : 0)}); //BottomRight
	NeighborIndices.Add({Index.X - 1, Index.Y - (IsOffset ? 0 : 1)}); //BottomLeft
	NeighborIndices.Add({Index.X, Index.Y - 1}); //Left
	NeighborIndices.Add({Index.X + 1, Index.Y - (IsOffset ? 0 : 1)}); //TopLeft

	LOG_DEBUG("CenterIndex: %d, %d", Index.X, Index.Y)

	for (auto NeighborIndex : NeighborIndices)
	{
		LOG_DEBUG("NeighborIndex: %d, %d", NeighborIndex.X, NeighborIndex.Y)
	}

	return NeighborIndices;
}

TOptional<FVector> UWorldGridSubsystem::GetWorldPosFromIndex(const FIntVector2 MapIndex)
{
	//TODO Check whether valid or blocked hex
	LOG_DEBUG("MapIndex: %d, %d", MapIndex.X, MapIndex.Y)
	const auto ColOffset = MapIndex.Y * AGridHex::Width + (MapIndex.X % 2 == 1 ? AGridHex::Width / 2 : 0);
	LOG_DEBUG("WorldPos: %s", *FVector(WorldConstants::FirstRowCoordinates + MapIndex.X * AGridHex::Height * 3/4, WorldConstants::FirstColumnCoordinates + ColOffset, AGridHex::ZCoordinate).ToString())
	return FVector(WorldConstants::FirstRowCoordinates + MapIndex.X * AGridHex::Height * 3/4, WorldConstants::FirstColumnCoordinates + ColOffset, AGridHex::ZCoordinate);
}
