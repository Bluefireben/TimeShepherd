#include "CoreLogic/City/CityResources.h"
#include "CoreLogic/City/City.h"
#include "CoreMinimal.h"
#include "TileGridInterface.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"

FCityResources::FCityResources()
{
	TotalResources = FResourcePackage();
}

void FCityResources::AddResources(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	TotalResources += ResourceTuple;
}

void FCityResources::AddResources(const FResourcePackage& ResourcePackage)
{
	TotalResources += ResourcePackage;
}

void FCityResources::RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	TotalResources += ResourceTuple;
}

void FCityResources::RemoveResources(const FResourcePackage& ResourcePackage)
{
	TotalResources += ResourcePackage;
}

void FCityResources::AddSource(FStationaryResourceStorage* Source)
{
	Source->AddObserver(this);
	Sources.Add(Source);
}

void FCityResources::RemoveSource(FStationaryResourceStorage* Source)
{
	Source->RemoveObserver(this);
	Sources.Remove(Source);
}

bool FCityResources::CanAfford(const FResourcePackage& Cost) const
{
	for (auto [ResourceType, Amount] : Cost)
	{
		for (const auto Storage : Sources)
		{
			Amount -= Storage->CurrentResources[ResourceType];
			if (Amount <= 0) break;
		}
		if (Amount > 0) return false;
	}
	return true;
}

TArray<FResourceRetrievalTicket> FCityResources::RequestResources(ATileGridInterface* SourcePosition, FResourcePackage& RequiredAmount)
{
	TArray<FResourceRetrievalTicket> RetrievalTickets;
	TMap<FStationaryResourceStorage*, uint16> DistanceMap;
	for (const auto Storage : Sources)
	{
		/*if (auto Path = SourcePosition->FindPath(Storage->StoragePosition); !Path.IsEmpty())
		{
			DistanceMap.Add(Storage, Path.Pop()->GetRealPathLength(Path)); //TODO Get actual path length
		} */ //TODO
	}

	DistanceMap.ValueSort([](const uint16 A, const uint16 B) { return A < B; });
	for (auto [Storage, Distance] : DistanceMap)
	{
		RetrievalTickets.Add(Storage->ReserveResources(RequiredAmount));
		if (RequiredAmount.IsEmpty()) return RetrievalTickets;
	}
	for (auto RetrievalTicket : RetrievalTickets)
	{
		RetrievalTicket.ReleaseResources();
	} //TODO Implement version where we return as many resources as possible
	return TArray<FResourceRetrievalTicket>();
}

bool FCityResources::PayResources(const FResourcePackage& Cost)
{
	auto RemainingCost = Cost;
	TArray<FResourceRetrievalTicket> RetrievalTickets;
	Sources = {}; //TODO Debug
	for (const auto Storage : Sources)
	{
		RetrievalTickets.Add(Storage->ReserveResources(RemainingCost));
		if (RemainingCost.IsEmpty()) break;
	}

	if (!RemainingCost.IsEmpty())
	{
		for (auto RetrievalTicket : RetrievalTickets) {
			RetrievalTicket.ReleaseResources();
		}
		return false;
	}

	for (auto RetrievalTicket : RetrievalTickets)
	{
		RetrievalTicket.DeleteResources();
	}
	return true;
}