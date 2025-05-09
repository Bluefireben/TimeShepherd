#include "Construction/Buildings/ClockTower.h"

FHexDistanceCategory FHexDistanceCategory::GetNextCategory()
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
	return FHexDistanceCategory(this, NextCategoryHexes);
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

void AClockTower::SelectClockCore(AClockCore* ClockCore, const int Index)
{
	//TODO Return old Core into inventory, modify maxRange, modify reachableGridSquares
	ClockCores[Index] = ClockCore;
	//TODO Add overlapping to arrays
}

void AClockTower::SubscribeToOnSpeedOfTimeChanged(const TMulticastDelegate<void(const FGuid, const float)>::FDelegate&& Delegate)
{
	OnSpeedOfTimeChanged.Add(Delegate);
}

void AClockTower::OnModifyUsage(AClockCore* ClockCore, const float NewUsage)
{
	const auto OldUsage = ClockCore->PercentageUsage; //TODO Get Range
	ClockCore->PercentageUsage = NewUsage;
	if(NewUsage < OldUsage) //Range decreased
	{
		//TODO Apply to everything
		for(auto [GridSquare, Distance] : AffectedGridSquares[ClockCore].GridSquareDistances) //TODO add begin and end to struct
		{
			if(Distance < OldUsage && Distance > NewUsage)
			{
				//TODO Remove
			}
		}
	}
}

void AClockTower::Pray(const uint16 Belief)
{
	//TODO Add Faith to global pool
}

void AClockTower::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}
