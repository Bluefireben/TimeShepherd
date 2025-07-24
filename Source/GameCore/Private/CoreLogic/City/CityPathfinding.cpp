#include "CoreLogic/City/CityPathfinding.h"
#include "TileGridInterface.h"

TArray<ATileGridInterface*> UCityPathfinding::GetPath(ATileGridInterface* Start, const ATileGridInterface* Target)
{
/*
	FlushGrid(Start);

	TArray<ATileGridInterface*> ToSearch = {};
	ToSearch.HeapPush(Start, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });

	auto Processed = TSet<ATileGridInterface*>();

	ATileGridInterface* CurrentTile;
	while (!ToSearch.IsEmpty())
	{
		ToSearch.HeapPop(CurrentTile, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });
		Processed.Add(CurrentTile);

		if (CurrentTile == Target)
		{
			TArray<ATileGridInterface*> ReturnPath;
			CurrentTile->GetPath(ReturnPath);
			return ReturnPath;
		}

		for (auto [_, Neighbor] : CurrentTile->GetNeighbors())
		{
			if (Processed.Contains(Neighbor)) continue;

			const auto AlreadyInToSearch = ToSearch.Contains(Neighbor);
			const auto CostToNeighbor = CurrentTile->GetG() + CurrentTile->GetTraverseCost();

			if (!AlreadyInToSearch || CostToNeighbor < Neighbor->GetG())
			{
				Neighbor->SetG(CostToNeighbor);
				Neighbor->SetPrevious(CurrentTile);
				if (!AlreadyInToSearch)
				{
					const auto NeighborLoc = Neighbor->GetActorLocation();
					const auto TargetLoc = Target->GetActorLocation();
					Neighbor->SetH(FMath::Abs(TargetLoc.X - NeighborLoc.X) + FMath::Abs(TargetLoc.Y - NeighborLoc.Y));
					ToSearch.HeapPush(Neighbor, [](const ATileGridInterface& A, const ATileGridInterface& B) { return A < B; });
				}
			}
		}
	}
	*/

	return TArray<ATileGridInterface*>();
}

void UCityPathfinding::FlushGrid(ATileGridInterface* StartTile)
{
	TArray<ATileGridInterface*> FlushedTiles;
	//StartTile->Flush(FlushedTiles);
}