#include "CoreLogic/Resources/ResourceStorages.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"

// -------------------------- ResourceStorage ------------------------------------

UResourceStorage::UResourceStorage(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight)
{
	AllowedResourceTypes = InAllowedResourceTypes;
	CurrentWeight = 0;
	MaxWeight = InMaxWeight;
	for (const auto ResourceType : AllowedResourceTypes)
	{
		StoredResources.Add(ResourceType, 0);
	}
}

void UResourceStorage::SetAllowedResources(const TArray<EResourceType>& InAllowedResourceTypes)
{
	AllowedResourceTypes = InAllowedResourceTypes;
	//TODO Remove Reserved Resources, cancel pending tickets for those resources, return all remaining resources to target warehouse/city
}

bool UResourceStorage::CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	const auto ResourceType = ResourceTuple.Key;
	const auto AvailableAmount = StoredResources.Find(ResourceType);
	return AvailableAmount && *AvailableAmount >= ResourceTuple.Value;
}

bool UResourceStorage::CanAfford(const UResourceAmount* ResourceAmount)
{
	for (auto [ResourceType, RequiredAmount] : *ResourceAmount)
	{
		const auto AvailableAmount = StoredResources.Find(ResourceType);
		if (!AvailableAmount || *AvailableAmount < RequiredAmount) return false;
	}
	return true;
}

UResourcePackage* UResourceStorage::GetTransferableAmount(UResourceAmount* SourceToTakeFrom)
{
	auto TransportableAmount = NewObject<UResourcePackage>();
	for (auto [ResourceType, AvailableAmount] : *SourceToTakeFrom)
	{
		TransportableAmount->Add({
			ResourceType,
			FMath::Min(AvailableAmount, FResourceUtility::GetWeight(ResourceType) - StoredResources[ResourceType])
		});
	}
	return TransportableAmount;
}

UResourcePackage* UResourceStorage::Transfer(UResourcePackage* PackageToTakeFrom)
{
	auto ResourcesTransferred = NewObject<UResourcePackage>();
	for (auto [ResourceType, Amount] : *PackageToTakeFrom)
	{
		const uint32 OpenSpace = OpenWeight() / FResourceUtility::GetWeight(ResourceType);
		const uint32 AmountToBeTransferred = FMath::Min(Amount, OpenSpace);
		ResourcesTransferred->Add({ResourceType, AmountToBeTransferred});
		StoredResources[ResourceType] += AmountToBeTransferred;

		for (const auto Observer : Observers)
		{
			if (Observer)
			{
				Observer->AddResources({ResourceType, AmountToBeTransferred});
			} //TODO Exchange observer for single reference, if only cityresources is going to be observing
		}
	}

	PackageToTakeFrom->Remove(ResourcesTransferred); //TODO
	return ResourcesTransferred;
}

void UResourceStorage::Remove(const TTuple<const EResourceType, const uint32> Amount)
{
	checkf(StoredResources[Amount.Key] < Amount.Value, TEXT("Removing too many Resources from ResourceAmount"))
	StoredResources[Amount.Key] -= Amount.Value;
}

void UResourceStorage::Remove(const UResourceAmount* OtherResourceAmount)
{
	for (const auto ResourcePair : *OtherResourceAmount)
	{
		Remove(ResourcePair);
	}
}

void UResourceStorage::Add(const TTuple<EResourceType, uint32> ResourceTuple)
{
	StoredResources[ResourceTuple.Key] += ResourceTuple.Value;
}

void UResourceStorage::Add(UResourceAmount* OtherResourceAmount)
{
	for (auto [ResourceType, Amount] : *OtherResourceAmount)
	{
		StoredResources[ResourceType] += Amount;
	}
}

// ----------------------------- StationaryResourceStorage ---------------------------------------

UStationaryResourceStorage::UStationaryResourceStorage()
{
	StoragePosition = nullptr;
}

void UStationaryResourceStorage::Init(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight,
	const ATileGridInterface* InStoragePosition)
{
	AllowedResourceTypes = InAllowedResourceTypes;
	StoragePosition = InStoragePosition;
	MaxWeight = InMaxWeight;
}

void UStationaryResourceStorage::Init(const float InMaxWeight, const ATileGridInterface* InStoragePosition)
{
	StoragePosition = InStoragePosition;
	MaxWeight = InMaxWeight;
}

/* TODO Deprecated
UResourceRetrievalTicket* UStationaryResourceStorage::ReserveResources(UResourcePackage* Resources)
{
	auto ResourcesToReserve = NewObject<UResourcePackage>();
	for (const auto [ResourceType, RequiredAmount] : *Resources)
	{
		const auto NumOfResourceTypeAvailable = AvailableResources[ResourceType];
		const auto AmountToBeReserved = FMath::Min(RequiredAmount, NumOfResourceTypeAvailable);
		ResourcesToReserve->Add({ResourceType, AmountToBeReserved});
	}
	Resources->Remove(ResourcesToReserve);
	const auto ResourceRetrievalTicket = NewObject<UResourceRetrievalTicket>();
	ResourceRetrievalTicket->Init(StoragePosition, this);
	return ResourceRetrievalTicket;
}*/

TTuple<UResourceRetrievalTicket*, uint32> UStationaryResourceStorage::TrySupply(UResourcePackage* ResourcesRequested, const uint32 TransportableWeight, const uint32 CurWeight, const TArray<const UResourcePackage*>& LockedResources)
{
	auto SuppliedWeight = 0;
	auto GetCurWeight = [=]{return SuppliedWeight + CurWeight;};
	const auto ResourcePackage = NewObject<UResourcePackage>();
	for (const auto [ResourceType, Amount] : *ResourcesRequested)
	{
		//if (LockedResources.Contains(ResourceType)) continue; TODO
		if (!AvailableResources.Contains(ResourceType)) continue;
		const auto NumReservableResources = FMath::Min(AvailableResources[ResourceType], Amount);
		const auto ResourceWeight = FResourceUtility::GetWeight(ResourceType);
		if (NumReservableResources * ResourceWeight + GetCurWeight() > TransportableWeight) {
			const auto NumTransportableResources = FMath::Floor((TransportableWeight - GetCurWeight()) / ResourceWeight);
			SuppliedWeight += NumTransportableResources * ResourceWeight;
			AvailableResources[ResourceType] -= Amount;
			ResourcePackage->Add(ResourceType, Amount);
			ResourcesRequested->Remove(ResourceType, Amount);
		} else
		{
			SuppliedWeight += NumReservableResources * ResourceWeight;
			AvailableResources[ResourceType] -= Amount;
			ResourcePackage->Add(ResourceType, Amount);
			ResourcesRequested->Remove(ResourceType, Amount);
		}
	} //TODO Check everything, expand

	const auto RetrievalTicket = NewObject<UResourceRetrievalTicket>();
	RetrievalTicket->Init(nullptr, this); //TODO GetTile
	const auto ReservationEntry = FReservationEntry(ResourcePackage, ResourcesRequested);
	Reservations.Add(RetrievalTicket, ReservationEntry);

	return {RetrievalTicket, SuppliedWeight};
}

UResourcePackage* UStationaryResourceStorage::Retrieve(const UResourceRetrievalTicket* RetrievalTicket)
{
	const auto ResourcesToRetrieve = Reservations.FindAndRemoveChecked(RetrievalTicket).ReservedResources;
	for (auto [ResourceType, AmountToBeRetrieved] : *ResourcesToRetrieve)
	{
		StoredResources[ResourceType] -= AmountToBeRetrieved;
		for (const auto Observer : Observers) //TODO Maybe just forward the entire UResourceAmount
		{
			if (Observer) //TODO Replace this idiotism with a delegate
			{
				Observer->RemoveResources({ResourceType, AmountToBeRetrieved});
			} //TODO Remove Observer if null to avoid stacking the array, find a way to avoid invalidating the iteration
		}
	}
	return ResourcesToRetrieve;
}

void UStationaryResourceStorage::ReleaseResources(const UResourceRetrievalTicket* ResourceRetrievalTicket)
{
	const auto [ReservedResources, CorrespondingCostPackage] = Reservations.FindAndRemoveChecked(ResourceRetrievalTicket);
	for (const auto [ResourceType, Amount] : *ReservedResources)
	{
		AvailableResources[ResourceType] += Amount;
	}
	if (CorrespondingCostPackage.IsValid())
	{
		CorrespondingCostPackage->Add(ReservedResources);
	}
}

bool UStationaryResourceStorage::CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	const auto ResourceType = ResourceTuple.Key;
	const auto AvailableAmount = AvailableResources.Find(ResourceType);
	return AvailableAmount && *AvailableAmount >= ResourceTuple.Value;
}

bool UStationaryResourceStorage::CanAfford(const UResourceAmount* ResourceAmount)
{
	for (auto [ResourceType, RequiredAmount] : *ResourceAmount)
	{
		const auto AvailableAmount = AvailableResources.Find(ResourceType);
		if (!AvailableAmount || *AvailableAmount < RequiredAmount) return false;
	}
	return true;
}

void UStationaryResourceStorage::AddObserver(FResourceStorageObserver* Observer)
{
	Observers.Add(Observer);
}

void UStationaryResourceStorage::RemoveObserver(FResourceStorageObserver* Observer)
{
	Observers.Remove(Observer);
}

const ATileGridInterface* UStationaryResourceStorage::GetTaskTile() const
{
	return StoragePosition;
}
