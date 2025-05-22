#include "CoreLogic/Resources/ResourceStorages.h"

// -------------------------- ResourceStorage ------------------------------------


FResourceStorage::FResourceStorage()

{
	CurrentWeight = 0;
	MaxWeight = 0;
	//TODO default init?
}

FResourceStorage::FResourceStorage(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight)
{
	CurrentResources = {};
	AllowedResourceTypes = InAllowedResourceTypes;
	CurrentWeight = 0;
	MaxWeight = InMaxWeight;
	Observers = {};
	for (const auto ResourceType : AllowedResourceTypes)
	{
		CurrentResources.Add(ResourceType, 0);
	}
}

void FResourceStorage::SetAllowedResources(const TArray<EResourceType>& InAllowedResourceTypes)
{
	AllowedResourceTypes = InAllowedResourceTypes;
	//TODO Remove Reserved Resources, cancel pending tickets for those resources, return all remaining resources to target warehouse/city
}

bool FResourceStorage::CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	const auto ResourceType = ResourceTuple.Key;
	const auto AvailableAmount = CurrentResources.Find(ResourceType);
	return AvailableAmount && *AvailableAmount >= ResourceTuple.Value;
}

bool FResourceStorage::CanAfford(const FResourceAmount& ResourceAmount)
{
	for (auto [ResourceType, RequiredAmount] : ResourceAmount)
	{
		if (const auto AvailableAmount = CurrentResources.Find(ResourceType);
			!AvailableAmount || *AvailableAmount < RequiredAmount)
			return false;
	}
	return true;
}

FResourcePackage FResourceStorage::GetTransferableAmount(FResourceAmount& SourceToTakeFrom)
{
	auto TransportableAmount = FResourcePackage();
	for (auto [ResourceType, AvailableAmount] : SourceToTakeFrom)
	{
		TransportableAmount += {
			ResourceType,
			FMath::Min(AvailableAmount, GetWeightOfResourceUnit(ResourceType) - CurrentResources[ResourceType])
		};
	}
	return TransportableAmount;
}

FResourcePackage FResourceStorage::Transfer(FResourcePackage& PackageToTakeFrom)
{
	FResourcePackage ResourcesTransferred = FResourcePackage();
	for (auto [ResourceType, Amount] : PackageToTakeFrom)
	{
		const uint32 OpenSpace = OpenWeight() / GetWeightOfResourceUnit(ResourceType);
		const uint32 AmountToBeTransferred = FMath::Min(Amount, OpenSpace);
		ResourcesTransferred += {ResourceType, AmountToBeTransferred};
		CurrentResources[ResourceType] += AmountToBeTransferred;

		for (const auto Observer : Observers)
		{
			if (Observer)
			{
				Observer->AddResources({ResourceType, AmountToBeTransferred});
			} //TODO Exchange observer for single reference, if only cityresources is going to be observing
		}
	}

	PackageToTakeFrom -= ResourcesTransferred;
	return ResourcesTransferred;
}

void FResourceStorage::operator-=(const TTuple<const EResourceType, const uint32> Amount)
{
	checkf(CurrentResources[Amount.Key] < Amount.Value, TEXT("Removing too many Resources from ResourceAmount"))
	CurrentResources[Amount.Key] -= Amount.Value;
}

void FResourceStorage::operator-=(const FResourceAmount& OtherResourceAmount)
{
	for (const auto ResourcePair : OtherResourceAmount)
	{
		*this -= ResourcePair;
	}
}

void FResourceStorage::operator+=(const TTuple<EResourceType, uint32> ResourceTuple)
{
	CurrentResources[ResourceTuple.Key] += ResourceTuple.Value;
}

void FResourceStorage::operator+=(FResourceAmount& OtherResourceAmount)
{
	for (auto [ResourceType, Amount] : OtherResourceAmount)
	{
		CurrentResources[ResourceType] += Amount;
	}
}

// ----------------------------- StationaryResourceStorage ---------------------------------------

FStationaryResourceStorage::FStationaryResourceStorage()
{
	StoragePosition = nullptr;
}

FStationaryResourceStorage::FStationaryResourceStorage(const TArray<EResourceType>& AllowedResourceTypes,
                                                       const float MaxWeight, const ATileGridInterface* InStoragePosition) : FResourceStorage(
	AllowedResourceTypes, MaxWeight)
{
	StoragePosition = InStoragePosition;
}

bool FStationaryResourceStorage::ReserveResourceTuple(TTuple<EResourceType, uint32>& ResourceTuple)
{
	auto [ResourceType, RequestedAmount] = ResourceTuple;
	const auto AvailableResources = CurrentResources[ResourceType] - ReservedResources[ResourceType];
	const auto AmountToBeReserved = FMath::Min(ResourceTuple.Value, AvailableResources);
	ReservedResources[ResourceType] += AmountToBeReserved;
	ResourceTuple.Value -= AmountToBeReserved;
	return ResourceTuple.Value == 0;
}

FResourceRetrievalTicket FStationaryResourceStorage::ReserveResources(FResourcePackage& Resources)
{
	auto ResourcesToReserve = FResourcePackage();
	for (const auto [ResourceType, RequiredAmount] : Resources)
	{
		const auto AvailableResources = CurrentResources[ResourceType] - ReservedResources[ResourceType];
		const auto AmountToBeReserved = FMath::Min(RequiredAmount, AvailableResources);
		ResourcesToReserve += {ResourceType, AmountToBeReserved};
	}
	Resources -= ResourcesToReserve;
	return FResourceRetrievalTicket(StoragePosition, ResourcesToReserve, this);
}

void FStationaryResourceStorage::Retrieve(const FResourceAmount& ResourcesToBeRetrieved)
{
	for (auto [ResourceType, AmountToBeRetrieved] : ResourcesToBeRetrieved)
	{
		CurrentResources[ResourceType] -= AmountToBeRetrieved;
		ReservedResources[ResourceType] -= AmountToBeRetrieved;
		for (const auto Observer : Observers) //TODO Maybe just forward the entire FResourceAmount
		{
			if (Observer) //TODO Replace this idiotism with a delegate
			{
				Observer->RemoveResources({ResourceType, AmountToBeRetrieved});
			} //TODO Remove Observer if null to avoid stacking the array, find a way to avoid invalidating the iteration
		}
	}
}

void FStationaryResourceStorage::ReleaseResources(FResourcePackage& Resources)
{
	for (const auto [ResourceType, AmountToBeReleased] : Resources)
	{
		ReservedResources[ResourceType] -= AmountToBeReleased;
	}
}

bool FStationaryResourceStorage::CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple)
{
	const auto ResourceType = ResourceTuple.Key;
	const auto AvailableAmount = CurrentResources.Find(ResourceType);
	return AvailableAmount && *AvailableAmount - ReservedResources[ResourceType] >= ResourceTuple.Value;
}

bool FStationaryResourceStorage::CanAfford(const FResourceAmount& ResourceAmount)
{
	for (auto [ResourceType, RequiredAmount] : ResourceAmount)
	{
		if (const auto AvailableAmount = CurrentResources.Find(ResourceType);
			!AvailableAmount || *AvailableAmount - ReservedResources[ResourceType] < RequiredAmount)
			return false;
	}
	return true;
}

void FStationaryResourceStorage::AddObserver(FResourceStorageObserver* Observer)
{
	Observer->AddResources(FResourcePackage(CurrentResources));
	Observers.Add(Observer);
}

void FStationaryResourceStorage::RemoveObserver(FResourceStorageObserver* Observer)
{
	Observer->RemoveResources(FResourcePackage(CurrentResources));
	Observers.Remove(Observer);
}