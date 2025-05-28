#include "Construction/Buildings/ClockTower.h"

#include "Construction/TileSystem/BuildingTile.h"
#include "Construction/TileSystem/EntryTile.h"

FDistanceCategory FDistanceCategory::GetNextCategory()
{
	TArray<AGridHex*> NextCategoryHexes;
	for (const auto Hex : Hexes)
	{
		for (const auto RelativePosition : TEnumRange<ERelativePosition>())
		{
			const auto Neighbor = Hex->GetNeighbor(RelativePosition);
			if (!Neighbor
				|| Hexes.Contains(Neighbor)
				|| PreviousCategory && PreviousCategory->Hexes.Contains(Neighbor)) continue;
			NextCategoryHexes.Add(Neighbor);
		}
	}
	return FDistanceCategory(NextCategoryHexes, this);
}

AClockTower::AClockTower()
{
}

void AClockTower::InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity)
{
	Super::InitBase(InTiles, InHexes, InCity);
	InitHexDistances(8);
}

void AClockTower::SetClockCoreSlots(const int NewSlotAmount)
{
	//TODO
	//Prevent downSizing with checkf
	//Add empty slots at end
}

void AClockTower::SelectClockCore(AClockCore* ClockCore, const int Index, const uint8 PercentUsage)
{
	//TODO Return old Core into inventory, modify maxRange, modify reachableGridSquares
	ClockCores[Index] = ClockCore;
	ApplyClockCore(ClockCore, PercentUsage);
}

void AClockTower::ApplyClockCore(const AClockCore* ClockCore, const uint8 TargetRange)
{
	const auto OldRange = ClockCore->CurRange;
	if(TargetRange < OldRange) //Decrease Range
	{
		for (auto CurRange = TargetRange + 1; CurRange <= OldRange; CurRange++)
		{
			for (const auto StoredTimeComponent : DistanceCategories[CurRange].TimeComponents)
			{
				StoredTimeComponent->RemoveClockCore(ClockCore->GetTimeFlow());
			}
		}
	} else //Increase Range
	{
		for (auto CurRange = OldRange; CurRange <= TargetRange; CurRange++)
		{
			for (const auto StoredTimeComponent : DistanceCategories[CurRange].TimeComponents)
			{
				StoredTimeComponent->AddClockCore(ClockCore->GetTimeFlow());
			}
		}
	}
	//TODO Visuals
}

void AClockTower::Pray(const uint16 Belief)
{
	//TODO Add Faith to global pool
}

void AClockTower::BeginDestroy()
{
	DistanceCategories.Empty();

	Super::BeginDestroy();
}

TArray<ABuildingTile*> AClockTower::GetEntryPoints() const
{
	TArray<ABuildingTile*> EntryPoints;
	for (const auto Tile : Tiles)
	{
		if (!Tile->IsA(AEntryTile::StaticClass())) continue;
		EntryPoints.Add(Tile);
	}
	return EntryPoints;
}

void AClockTower::RegisterTimeComponent(UTimeComponent* ObjectTimeComponent, TArray<AGridHex*> ObjectHexes)
{
	auto FurthestDistance = 0;
	for (uint8 Distance = 0; Distance < DistanceCategories.Num(); Distance++)
	{
		if (ObjectHexes.Num() == 0) break;
		const auto DistanceCategory = DistanceCategories[Distance];
		for (int HexIndex = 0; HexIndex < ObjectHexes.Num(); HexIndex++)
		{
			if (!DistanceCategory.Hexes.Contains(ObjectHexes[HexIndex])) continue;
			if (FurthestDistance < Distance) FurthestDistance = Distance;
			ObjectHexes.RemoveAt(HexIndex);
			HexIndex--;
		}
	}
	DistanceCategories[FurthestDistance].TimeComponents.Add(ObjectTimeComponent);
}

void AClockTower::SweepSetActive()
{
	auto ParsedNodes = TArray<ATileGridInterface*>();

	for (auto Tile : Tiles)
	{
		//TODO Sweep, pathfinding utility?
	}
}


void AClockTower::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AClockTower::InitHexDistances(const uint8 Range)
{
	auto BorderHexes = Hexes;
	BorderHexes.RemoveAt(0); //Remove CenterHex
	DistanceCategories.Add(FDistanceCategory(BorderHexes, nullptr)); //Set first Category
	UpdateHexDistances(Range);
}

void AClockTower::UpdateHexDistances(const uint8 NewRange)
{
	for (auto CurRange = DistanceCategories.Num() - 1; CurRange < NewRange; CurRange++)
	{
		DistanceCategories.Add(DistanceCategories[CurRange].GetNextCategory());
	}
}
