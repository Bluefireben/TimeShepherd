#include "Construction/ConstructionManager.h"

#include "WorldGridSubsystem.h"
#include "CoreLogic/City/City.h"
#include "CommonUtil/CustomLogs.h"
#include "DataStructures/ZipContainer.h"
#include "Construction/Buildings/Stubs/RoadStub.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Construction/TileSystem/BuildingTile.h"

UConstructionManager* UConstructionManager::GetConstructionManager(UCity* InCurrentCity)
{
	checkf(InCurrentCity, TEXT("ConstructionManager initialized with nullptr"))

	if (!Instance)
	{
		Instance = NewObject<UConstructionManager>();
		Instance->AddToRoot();
	}
	Instance->City = InCurrentCity;
	Instance->World = InCurrentCity->GetWorld();
	checkf(Instance->World, TEXT("World is nullptr"))
	Instance->PlayerController = UGameplayStatics::GetPlayerController(Instance->World, 0);
	return Instance;
}

UConstructionManager::UConstructionManager()
{
	PlayerController = nullptr;
	World = nullptr;
	CurrentConstructableStub = nullptr;
	CurrentCenter = FVector(0, 0, 0);
	CurrentHexes = TArray<AGridHex*>();
	WasValidLastTick = true;
	CurrentBuildingAffordable = false;
	CurrentLocationValidPlacement = false;
	City = nullptr;
	CurrentCost = FResourcePackage();
	NeedsToTick = false;
}

void UConstructionManager::SelectConstructable(const EConstructableType ConstructableType)
{
	if (CurrentConstructableStub) CurrentConstructableStub->Destroy();

	AGridHex* HitHex = nullptr;
	FVector SpawnPos = FVector(0);
	GetMouseLineTraceHit(HitHex, SpawnPos);
	CurrentConstructableStub = FBuildingFactory::CreateStub(ConstructableType, City->GetWorld(), SpawnPos);
	//TODO Fix Spawnpos to snap to grid?
	CurrentCost = FBuildingFactory::GetBuildingCost(ConstructableType);
	NeedsToTick = true;
	PlayerController->bShowMouseCursor = false;
}

void UConstructionManager::CancelSelection()
{
	if (!CurrentConstructableStub) return;
	NeedsToTick = false;
	CurrentConstructableStub->Destroy();
	CurrentConstructableStub = nullptr;
	PlayerController->bShowMouseCursor = true;
}

void UConstructionManager::PlaceConstructable()
{
	if (!CurrentBuildingAffordable)
		LOG(LogCycleConstruction, Display, "Can't afford") // TODO return, error sound effect, "can't afford" text
	if (!CurrentConstructableStub || !CurrentLocationValidPlacement)
		LOG_RETURN(LogCycleConstruction, Display, "Invalid Placement")

	if (!City->PayResources(CurrentConstructableStub->GetCost()))
	{
		LOG(LogCycleConstruction, Display, "Paying Resources Failed")
		//TODO return
	}

	if (CurrentConstructableStub.IsA(ARoadStub::StaticClass())) //Road
	{
		const auto RoadTile = FBuildingFactory::CreateRoad(Cast<ARoadStub>(CurrentConstructableStub), City);
		TArray<ATile*> Tiles = {RoadTile};
		CurrentConstructableStub->ConnectTiles(Tiles);
		CurrentHexes[0]->PlaceTile(RoadTile);
	}
	else //Building
	{
		const auto ConstructionSite = FBuildingFactory::CreateConstructionSite(Cast<ABuildingStub>(CurrentConstructableStub), City);
		ConstructionSite->SetActorLocation(CurrentCenter);
		ConstructionSite->StoreHexes(CurrentHexes);

		//Connect the Construction Site's Tiles to neighbors, where the building has a connection
		auto Tiles = ConstructionSite->GetTiles();
		CurrentConstructableStub->ConnectTiles(Tiles);
		//TODO Figure out why ABuildingTile cannot be used in connectTiles, it is subclass of ATile, so no reason not to work
		for (auto [GridSquare, BuildingTile] : TZipContainer(CurrentHexes, Tiles))
		{
			BuildingTile->SetActorLocation(GridSquare->GetActorLocation()); //TODO Change Z Coordinate?
			GridSquare->PlaceTile(BuildingTile);
		}
	}
	CheckValidPlacement(); //Placement position just became invalid, mark as such
}

void UConstructionManager::Tick(float DeltaTime)
{
	if (!NeedsToTick) return;
	if (!CurrentConstructableStub)
		LOG_RETURN(LogCycleConstruction, Warning, "Invalid ConstructableStub")
	//CurrentBuildingAffordable = City->CanAfford(CurrentCost);
	CurrentBuildingAffordable = true; //TODO Debug only
	if (IsValidPlacement() && !WasValidLastTick)
	{
		WasValidLastTick = true;
		CurrentConstructableStub->DisplayValidity(true);
	}
	else if (!IsValidPlacement() && WasValidLastTick)
	{
		WasValidLastTick = false;
		CurrentConstructableStub->DisplayValidity(false);
	}
	HandleBuildingHovering();
}

TStatId UConstructionManager::GetStatId() const
{
	return UObject::GetStatID();
}

//----------------------------------- Private ----------------------------------------------

void UConstructionManager::HandleBuildingHovering()
{
	//TODO GoldMine has 2 different positions when hovering around top corner of a hex.
	AGridHex* HitHex;
	FVector HitPos;
	if (!GetMouseLineTraceHit(HitHex, HitPos)) return;
	ConstructableHoveredAt(HitHex, HitPos);
}

bool UConstructionManager::GetMouseLineTraceHit(AGridHex*& HitHex, FVector& HitPos) const
{
	FVector WorldLocation, WorldDirection;
	checkf(PlayerController, TEXT("Invalid Player Controller"))
	PlayerController->DeprojectMousePositionToWorld(WorldLocation, WorldDirection);
	const FVector TraceStart = WorldLocation;
	const FVector TraceEnd = TraceStart + WorldDirection * 30000.0f; //TODO Figure out how long trace needs to be
	TArray<FHitResult> Hits;
	World->LineTraceMultiByChannel(Hits, TraceStart, TraceEnd, ECC_GameTraceChannel1);
	if (Hits.IsEmpty())
	{
		LOG_DEBUG("Nothing hit")
		return false;
	}
	for (auto Hit : Hits)
	{
		if (const auto HitActor = Cast<AGridHex>(Hit.GetActor()))
		{
			HitHex = HitActor;
			HitPos = Hit.Location;
			return true;
		}
	}
	return false;
}

void UConstructionManager::ConstructableHoveredAt(AGridHex* HitHex, const FVector& LineTraceHitPos)
{
	if (!CurrentConstructableStub)
	{
		LOG_RETURN(LogCycleConstruction, Warning, "No selected Building when BuildingHoveredAt is called")
	}
	const auto [CenterHex, CenterPos] = GetCenterData(HitHex, LineTraceHitPos);
	if (!CenterHex) return;
	if (CurrentCenter == CenterPos) return;

	const auto Hexes = FConstructionUtility::ResolveGraphOnGrid<AGridHex>(
		CenterHex, CurrentConstructableStub->GetConstructableData()->Tiles);
	if (Hexes.IsEmpty()) return; //Building would be outside buildable area
	CurrentCenter = CenterPos;
	CurrentHexes = Hexes;

	CheckValidPlacement();
	CurrentConstructableStub->SetActorLocation(CurrentCenter);
}

void UConstructionManager::RotateClockwise()
{
	CurrentConstructableStub->Rotate(Clockwise);
	CheckValidPlacement();
}

void UConstructionManager::RotateCounterclockwise()
{
	CurrentConstructableStub->Rotate(CounterClockwise);
	CheckValidPlacement();
}


void UConstructionManager::CheckValidPlacement()
{
	UnmarkHexes(CurrentlyMarkedHexes);

	const auto& InvalidHexes = CurrentConstructableStub->GetInvalidHexes(CurrentHexes); //TODO Stores as reference? Good idea?
	MarkHexes(InvalidHexes);

	CurrentlyMarkedHexes = InvalidHexes;
	CurrentLocationValidPlacement = InvalidHexes.IsEmpty();

	CurrentConstructableStub->UpdatePosition(CurrentHexes, IsValidPlacement());
}

bool UConstructionManager::IsValidPlacement() const
{
	return CurrentBuildingAffordable && CurrentLocationValidPlacement;
}

//-------------------------------------------------------------------------------------------------------------------
//Utility Implementation

FVector UConstructionManager::GetNodePosition(const FVector& CenterPos, const EPositionInHex PositionInHex)
{
	constexpr float Radius = AGridHex::Height/ 2; //Equal to Side-length in regular hexagon
	constexpr float HalfRadius = Radius / 2;
	constexpr float EdgeCenterXDiff = Radius * 3 / 4;
	constexpr float EdgeCenterYDiff = AGridHex::Apothem / 2;
	auto NodePos = CenterPos;

	switch (PositionInHex)
	{
	case EPositionInHex::Center:
		break;
	case EPositionInHex::NorthCorner: NodePos.X += Radius;
		break;
	case EPositionInHex::NorthEastEdge: NodePos.X += EdgeCenterXDiff;
		NodePos.Y += EdgeCenterYDiff;
		break;
	case EPositionInHex::NorthEastCorner: NodePos.X += HalfRadius;
		NodePos.Y += AGridHex::Apothem;
		break;
	case EPositionInHex::EastEdge: NodePos.Y += EdgeCenterYDiff;
		break;
	case EPositionInHex::SouthEastCorner: NodePos.X -= HalfRadius;
		NodePos.Y += AGridHex::Apothem;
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
		NodePos.Y -= AGridHex::Apothem;
		break;
	case EPositionInHex::WestEdge: NodePos.Y -= EdgeCenterYDiff;
		break;
	case EPositionInHex::NorthWestCorner: NodePos.X += HalfRadius;
		NodePos.Y -= AGridHex::Apothem;
		break;
	case EPositionInHex::NorthWestEdge: NodePos.X += EdgeCenterXDiff;
		NodePos.Y -= EdgeCenterYDiff;
		break;
	default: LOG(LogCycleConstruction, Warning, "Enum-Argument PositionInHex out of bounds in GetWorldPosFromHex");
	}

	return NodePos;
}

TTuple<AGridHex*, FVector> UConstructionManager::GetCenterData(AGridHex* HitHex, const FVector& HitPos) const
{
	const auto CenterPosType = CurrentConstructableStub->GetCenterPositionType();
	const FVector HitHexCenter = HitHex->GetActorLocation();

	auto GetClosestIndex = []<typename StaticArrayType>(StaticArrayType Distances)
	{
		uint8 LowestDistanceIndex = 0;
		for (uint8 Idx = 1; Idx < Distances.Num(); Idx++)
		{
			if (Distances[Idx] < Distances[LowestDistanceIndex])
			{
				LowestDistanceIndex = Idx;
			}
		}

		return LowestDistanceIndex;
	};

	auto HexFromLeftDiagonalEdge = [=](const bool IsEdgeAboveHex) -> TTuple<AGridHex*, FVector>
	{
		TStaticArray<float, 4> LDiagEdgeDistances; //TopLeft -> Clockwise

		const auto NorthEastEdgePosition1 = GetNodePosition(
			FVector(HitHexCenter.X, HitHexCenter.Y - AGridHex::Width, AGridHex::ZCoordinate),
			EPositionInHex::NorthEastEdge);
		const auto NorthEastEdgePosition2 = GetNodePosition(HitHexCenter, EPositionInHex::NorthEastEdge);
		const auto SouthEastEdgePosition1 = GetNodePosition(HitHexCenter, EPositionInHex::SouthWestEdge);
		const auto SouthEastEdgePosition2 = GetNodePosition(
			FVector(HitHexCenter.X, HitHexCenter.Y + AGridHex::Width, AGridHex::ZCoordinate),
			EPositionInHex::SouthWestEdge);

		LDiagEdgeDistances[0] = FVector::Distance(HitPos, NorthEastEdgePosition1);
		LDiagEdgeDistances[1] = FVector::Distance(HitPos, NorthEastEdgePosition2);
		LDiagEdgeDistances[2] = FVector::Distance(HitPos, SouthEastEdgePosition1);
		LDiagEdgeDistances[3] = FVector::Distance(HitPos, SouthEastEdgePosition2);

		switch (GetClosestIndex(LDiagEdgeDistances))
		{
		case 0: return {IsEdgeAboveHex ? HitHex->GetNeighbor(Left) : HitHex->GetNeighbor(TopLeft), NorthEastEdgePosition1};
		case 1: return {IsEdgeAboveHex ? HitHex : HitHex->GetNeighbor(TopRight), NorthEastEdgePosition2};
		case 2: return {IsEdgeAboveHex ? HitHex->GetNeighbor(BottomLeft) : HitHex, SouthEastEdgePosition1};
		case 3: return {IsEdgeAboveHex ? HitHex->GetNeighbor(BottomRight) : HitHex->GetNeighbor(Right), SouthEastEdgePosition2};
		default: checkf(false, TEXT("Code Error: Invalid case"));
			return {nullptr, FVector()};
		}
	};

	auto HexFromRightDiagonalEdge = [=](const bool IsEdgeAboveHex) -> TTuple<AGridHex*, FVector>
	{
		TStaticArray<float, 4> RDiagEdgeDistances; //TopLeft -> Clockwise

		const auto NorthWestEdge1 = GetNodePosition(HitHexCenter, EPositionInHex::NorthWestEdge);
		const auto NorthWestEdge2 = GetNodePosition(
			FVector(HitHexCenter.X, HitHexCenter.Y + AGridHex::Width, AGridHex::ZCoordinate),
			EPositionInHex::NorthWestEdge);
		const auto SouthEastEdge1 = GetNodePosition(
			FVector(HitHexCenter.X, HitHexCenter.Y - AGridHex::Width, AGridHex::ZCoordinate),
			EPositionInHex::SouthEastEdge);
		const auto SouthEastEdge2 = GetNodePosition(HitHexCenter, EPositionInHex::SouthEastEdge);

		RDiagEdgeDistances[0] = FVector::Distance(HitPos, NorthWestEdge1);
		RDiagEdgeDistances[1] = FVector::Distance(HitPos, NorthWestEdge2);
		RDiagEdgeDistances[2] = FVector::Distance(HitPos, SouthEastEdge1);
		RDiagEdgeDistances[3] = FVector::Distance(HitPos, SouthEastEdge2);

		switch (GetClosestIndex(RDiagEdgeDistances))
		{
		case 0: return {IsEdgeAboveHex ? HitHex : HitHex->GetNeighbor(TopLeft), NorthWestEdge1};
		case 1: return {IsEdgeAboveHex ? HitHex->GetNeighbor(Right) : HitHex->GetNeighbor(TopRight), NorthWestEdge2};
		case 2: return {IsEdgeAboveHex ? HitHex->GetNeighbor(BottomLeft) : HitHex->GetNeighbor(Left), SouthEastEdge1};
		case 3: return {IsEdgeAboveHex ? HitHex->GetNeighbor(BottomRight) : HitHex, SouthEastEdge2};
		default: checkf(false, TEXT("Code Error: Invalid case"));
			return {nullptr, FVector()};
		}
	};

	auto HexFromVerticalEdge = [=](const bool IsEdgeRightOfHex) -> TTuple<AGridHex*, FVector>
	{
		TStaticArray<float, 4> VerticalEdgeDistances; //Top -> Clockwise

		const auto VerticalEdgeAbove = FVector(HitHexCenter.X + AGridHex::Height * 3 / 4, HitHexCenter.Y,
																	 AGridHex::ZCoordinate);
		const auto VerticalEdgeToRight = GetNodePosition(HitHexCenter, EPositionInHex::EastEdge);
		const auto VerticalEdgeBelow = FVector(HitHexCenter.X - AGridHex::Height * 3 / 4, HitHexCenter.Y,
																	 AGridHex::ZCoordinate);
		const auto VerticalEdgeToLeft = GetNodePosition(HitHexCenter, EPositionInHex::WestEdge);

		VerticalEdgeDistances[0] = FVector::Distance(HitPos, VerticalEdgeAbove);
		VerticalEdgeDistances[1] = FVector::Distance(HitPos, VerticalEdgeToRight);
		VerticalEdgeDistances[2] = FVector::Distance(HitPos, VerticalEdgeBelow);
		VerticalEdgeDistances[3] = FVector::Distance(HitPos, VerticalEdgeToLeft);

		switch (GetClosestIndex(VerticalEdgeDistances))
		{
		case 0: return {IsEdgeRightOfHex ? HitHex->GetNeighbor(TopLeft) : HitHex->GetNeighbor(TopRight), VerticalEdgeAbove};
		case 1: return {IsEdgeRightOfHex ? HitHex : HitHex->GetNeighbor(Right), VerticalEdgeToRight};
		case 2: return {IsEdgeRightOfHex ? HitHex->GetNeighbor(BottomLeft) : HitHex->GetNeighbor(BottomRight), VerticalEdgeBelow};
		case 3: return {IsEdgeRightOfHex ? HitHex->GetNeighbor(Left) : HitHex, VerticalEdgeToLeft};
		default: checkf(false, TEXT("Code Error: Invalid case"));
			return {nullptr, FVector()};
		}
	};

	//0 = TopRight, 1 = Below, 2 = TopLeft
	auto HexFromTriangleCorners = [=](const uint8 NeighborIdx) -> TTuple<AGridHex*, FVector>
	{
		TStaticArray<float, 3> TriangleCornerDistances;

		const auto NorthCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::NorthCorner);
		const auto SouthEastCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::SouthEastCorner);
		const auto SouthWestCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::SouthWestCorner);

		TriangleCornerDistances[0] = FVector::Distance(HitPos, NorthCornerPosition);
		TriangleCornerDistances[1] = FVector::Distance(HitPos, SouthEastCornerPosition);
		TriangleCornerDistances[2] = FVector::Distance(HitPos, SouthWestCornerPosition);

		switch (GetClosestIndex(TriangleCornerDistances))
		{
		case 0:
			return {
				NeighborIdx == 0 ? HitHex->GetNeighbor(TopRight) : NeighborIdx == 1 ? HitHex : HitHex->GetNeighbor(TopLeft),
				NorthCornerPosition
			};
		case 1:
			return {
				NeighborIdx == 0 ? HitHex->GetNeighbor(Right) : NeighborIdx == 1 ? HitHex->GetNeighbor(BottomRight) : HitHex,
				SouthEastCornerPosition
			};
		case 2:
			return {
				NeighborIdx == 0 ? HitHex : NeighborIdx == 1 ? HitHex->GetNeighbor(BottomLeft) : HitHex->GetNeighbor(Left),
				SouthWestCornerPosition
			};
		default: checkf(false, TEXT("Code Error: Invalid case"));
			return {nullptr, FVector()};
		}
	};

	//0 = Above, 1 = BottomRight, 2 = BottomLeft

	auto HexFromReverseTriangleCorners = [=](const uint8 NeighborIdx) -> TTuple<AGridHex*, FVector>
	{
		TStaticArray<float, 3> ReverseTriangleCornerDistances;

		const auto NorthEastCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::NorthEastCorner);
		const auto SouthCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::SouthCorner);
		const auto NorthWestCornerPosition = GetNodePosition(HitHexCenter, EPositionInHex::NorthWestCorner);

		ReverseTriangleCornerDistances[0] = FVector::Distance(HitPos, NorthEastCornerPosition);
		ReverseTriangleCornerDistances[1] = FVector::Distance(HitPos, SouthCornerPosition);
		ReverseTriangleCornerDistances[2] = FVector::Distance(HitPos, NorthWestCornerPosition);

		switch (GetClosestIndex(ReverseTriangleCornerDistances))
		{
		case 0:
			return {
				NeighborIdx == 0 ? HitHex->GetNeighbor(TopRight) : NeighborIdx == 1 ? HitHex->GetNeighbor(Right) : HitHex,
				NorthEastCornerPosition
			};
		case 1:
			return {
				NeighborIdx == 0 ? HitHex : NeighborIdx == 1 ? HitHex->GetNeighbor(BottomRight) : HitHex->GetNeighbor(BottomLeft),
				SouthCornerPosition
			};
		case 2:
			return {
				NeighborIdx == 0 ? HitHex->GetNeighbor(TopLeft) : NeighborIdx == 1 ? HitHex : HitHex->GetNeighbor(Left),
				NorthWestCornerPosition
			};
		default: checkf(false, TEXT("Code Error: Invalid case"));
			return {nullptr, FVector()};
		}
	};

	switch (CenterPosType)
	{
	case EPositionInHex::Center: return {HitHex, HitHex->GetActorLocation()};
	case EPositionInHex::NorthCorner: return HexFromTriangleCorners(1);
	case EPositionInHex::NorthEastEdge: return HexFromLeftDiagonalEdge(true);
	case EPositionInHex::NorthEastCorner: return HexFromReverseTriangleCorners(2);
	case EPositionInHex::EastEdge: return HexFromVerticalEdge(true);
	case EPositionInHex::SouthEastCorner: return HexFromTriangleCorners(2);
	case EPositionInHex::SouthEastEdge: return HexFromRightDiagonalEdge(false);
	case EPositionInHex::SouthCorner: return HexFromReverseTriangleCorners(0);
	case EPositionInHex::SouthWestEdge: return HexFromLeftDiagonalEdge(false);
	case EPositionInHex::SouthWestCorner: return HexFromTriangleCorners(0);
	case EPositionInHex::WestEdge: return HexFromVerticalEdge(false);
	case EPositionInHex::NorthWestCorner: return HexFromReverseTriangleCorners(1);
	case EPositionInHex::NorthWestEdge: return HexFromRightDiagonalEdge(true);
	default: checkf(false, TEXT("Code Error: Invalid case"))
		return {nullptr, FVector()};
	}
}

void UConstructionManager::MarkHexes(TArray<AGridHex*> Hexes)
{
	//TODO Implement
}

void UConstructionManager::UnmarkHexes(TArray<AGridHex*> Hexes)
{
	//TODO Implement
}
