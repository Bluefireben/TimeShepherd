#include "Construction/Buildings/ClockTower.h"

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
	return FDistanceCategory(this, NextCategoryHexes);
}

AClockTower::AClockTower()
{
	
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

void AClockTower::SubscribeToOnSpeedOfTimeChanged(const TMulticastDelegate<void(const FGuid, const float)>::FDelegate&& Delegate)
{
	OnSpeedOfTimeChanged.Add(Delegate);
}

void AClockTower::ApplyClockCore(const AClockCore* ClockCore, const uint8 TargetRange)
{
	const auto OldRange = ClockCore->CurRange;
	if(TargetRange < OldRange)
	{
		for (auto CurRange = TargetRange + 1; CurRange <= OldRange; CurRange++)
		{
			//TODO ?
		}
	} else
	{
		for (auto CurRange = OldRange; CurRange <= TargetRange; CurRange++)
		{
			//TODO
		}
	}
}

void AClockTower::Pray(const uint16 Belief)
{
	//TODO Add Faith to global pool
}

void AClockTower::BeginDestroy()
{
	HexDistances.Empty();
	
	Super::BeginDestroy();
}


void AClockTower::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

void AClockTower::InitHexDistances(const uint8 Range)
{
	auto BorderTiles = Tiles;
	BorderTiles.RemoveAt(0);
	// HexDistances.Add(0); //TODO Clocktower knows own hexes
}

void AClockTower::UpdateHexDistances(const uint8 NewRange)
{
	const auto MaxCachedRange = (*HexDistances.end().operator--()).Key; //TODO Test
	for (auto CurRange = MaxCachedRange; CurRange < NewRange; CurRange++)
	{
		HexDistances.Add(CurRange + 1, HexDistances[CurRange].GetNextCategory());
	}
}
