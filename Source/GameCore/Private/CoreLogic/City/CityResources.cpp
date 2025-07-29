#include "CoreLogic/City/CityResources.h"
#include "CoreLogic/City/City.h"

UCityResources::UCityResources()
{
	TotalResources = NewObject<UResourcePackage>();
}

void UCityResources::Init(uint8* InRoadLevel)
{
	RoadLevel = InRoadLevel;
}

void UCityResources::AddResources(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	TotalResources->Add(ResourceTuple);
}

void UCityResources::AddResources(const UResourcePackage* ResourcePackage)
{
	TotalResources->Add(ResourcePackage);
}

void UCityResources::RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	TotalResources->Remove(ResourceTuple);
}

void UCityResources::RemoveResources(const UResourcePackage* ResourcePackage)
{
	TotalResources->Remove(ResourcePackage);
}

void UCityResources::AddSource(UStationaryResourceStorage* Source)
{
	Source->AddObserver(this);
	Sources.Add(Source);
}

void UCityResources::RemoveSource(UStationaryResourceStorage* Source)
{
	Source->RemoveObserver(this);
	Sources.Remove(Source);
}

bool UCityResources::CanAfford(const UResourcePackage& Cost) const
{
	for (auto [ResourceType, Amount] : Cost)
	{
		for (const auto Storage : Sources)
		{
			Amount -= Storage->StoredResources[ResourceType];
			if (Amount <= 0) break;
		}
		if (Amount > 0) return false;
	}
	return true;
}

TArray<UResourceRetrievalTicket*> UCityResources::TryReserveResourceChunk(UResourcePackage* DesiredResources, const ATileGridInterface* TargetTile)
{
	uint8 CurWeight = 0;
	TArray<UResourceRetrievalTicket*> RetrievalTickets;
	for (const auto Storage : Sources)
	{//TODO Locked Resources
		const auto [RetrievalTicket, SuppliedWeight] = Storage->TrySupply(DesiredResources, MaxWeightTable[*RoadLevel], CurWeight, {});
		RetrievalTickets.Add(RetrievalTicket);
		if (DesiredResources->IsEmpty()) return RetrievalTickets;

		CurWeight += SuppliedWeight;
	}
	if (CurWeight < MinWeightTable[*RoadLevel]) return {}; //Not enough for a run to be worth
	return RetrievalTickets;
}

TArray<UResourceRetrievalTicket*> UCityResources::RequestResources(ATileGridInterface* SourcePosition, UResourcePackage* RequiredAmount)
{
	TArray<UResourceRetrievalTicket*> RetrievalTickets;
	TMap<UStationaryResourceStorage*, uint16> DistanceMap;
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
		if (RequiredAmount->IsEmpty()) return RetrievalTickets;
	}
	for (auto RetrievalTicket : RetrievalTickets)
	{
		RetrievalTicket->ReleaseResources();
	} //TODO Implement version where we return as many resources as possible
	return TArray<UResourceRetrievalTicket*>();
}

bool UCityResources::PayResources(UResourcePackage* Cost)
{
	auto RemainingCost = Cost;
	TArray<UResourceRetrievalTicket*> RetrievalTickets;
	Sources = {}; //TODO Debug
	for (auto Storage : Sources)
	{
		//RetrievalTickets.Add(Storage->ReserveResources(RemainingCost)); TODO
		if (RemainingCost->IsEmpty()) break;
	}

	if (!RemainingCost->IsEmpty())
	{
		for (auto RetrievalTicket : RetrievalTickets) {
			RetrievalTicket->ReleaseResources();
		}
		return false;
	}

	for (auto RetrievalTicket : RetrievalTickets)
	{
		RetrievalTicket->DeleteResources();
	}
	return true;
}