#include "CoreLogic/City/Pathfinding.h"
#include "Tile.h"

TArray<ATile*> FPathfinding::GetPath(ATile* Start, const ATile* Target)
{
	FlushGrid(Start);

	TArray<ATile*> ToSearch = {};
	ToSearch.HeapPush(Start, [](const ATile& A, const ATile& B) { return A < B; });

	auto Processed = TSet<ATile*>();

	ATile* CurrentTile;
	while (!ToSearch.IsEmpty())
	{
		ToSearch.HeapPop(CurrentTile, [](const ATile& A, const ATile& B) { return A < B; });
		Processed.Add(CurrentTile);

		if (CurrentTile == Target)
		{
			TArray<ATile*> ReturnPath;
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
					ToSearch.HeapPush(Neighbor, [](const ATile& A, const ATile& B) { return A < B; });
				}
			}
		}
	}

	return TArray<ATile*>();
}

void FPathfinding::FlushGrid(ATile* StartTile)
{
	TArray<ATile*> FlushedTiles;
	StartTile->Flush(FlushedTiles);
}