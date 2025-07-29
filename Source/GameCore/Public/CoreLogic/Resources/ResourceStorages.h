#pragma once
#include "CoreLogic/City/Tasks/TaskBuilding.h"
#include "Resources/ResourceAmount.h"
#include "ResourceStorages.generated.h"

class UResourceRetrievalTicket;
class ATileGridInterface;

class GAMECORE_API FResourceStorageObserver
{
public: //TODO Rework this
	virtual ~FResourceStorageObserver() = default;
	virtual void AddResources(const UResourcePackage* ResourcePackage) = 0;
	virtual void AddResources(const TTuple<EResourceType, uint32>& ResourceTuple) = 0;
	virtual void RemoveResources(const UResourcePackage* ResourcePackage) = 0;
	virtual void RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple) = 0;
	//TODO Check whether true virtual function is fine
};

USTRUCT()
struct FReservationEntry
{
	GENERATED_BODY()

	FReservationEntry() = default;
	explicit FReservationEntry(UResourcePackage* ReservedResources, UResourcePackage* CorrespondingCostPackage)
		: ReservedResources(ReservedResources), CorrespondingCostPackage(CorrespondingCostPackage){}
	
	UPROPERTY()
	UResourcePackage* ReservedResources;
	TWeakObjectPtr<UResourcePackage> CorrespondingCostPackage; // Used to return resources to cost package if reservation is canceled
};

UCLASS(BlueprintType)
class GAMECORE_API UResourceStorage : public UResourceAmount
{
	GENERATED_BODY()
public:
	UResourceStorage() = default;
	explicit UResourceStorage(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight);

	TArray<EResourceType> AllowedResourceTypes;
	float CurrentWeight;
	float MaxWeight;

	FORCEINLINE float OpenWeight() const { return MaxWeight - CurrentWeight; }

	void SetAllowedResources(const TArray<EResourceType>& InAllowedResourceTypes);

	//ResourceFlow Management
	virtual bool CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple);
	virtual bool CanAfford(const UResourceAmount* ResourceAmount);
	UResourcePackage* GetTransferableAmount(UResourceAmount* SourceToTakeFrom);

	/**
	 * Inserts as many Resources from [PackageToTakeFrom] into this storage as possible and removes
	 * all added Resources from [PackageToTakeFrom]
	 * @param PackageToTakeFrom
	 * @return A package containing the amount of resources transferred
	 */
	UResourcePackage* Transfer(UResourcePackage* PackageToTakeFrom);

protected:
	TArray<FResourceStorageObserver*> Observers;

	//Internal Modification Operations
	void Remove(const TTuple<const EResourceType, const uint32> Amount);
	void Remove(const UResourceAmount* OtherResourceAmount);
	void Add(const TTuple<EResourceType, uint32> ResourceTuple);
	void Add(UResourceAmount* OtherResourceAmount);
};

UCLASS(BlueprintType)
class GAMECORE_API UStationaryResourceStorage final : public UResourceStorage, public ITaskBuilding
{
	GENERATED_BODY()
public:
	UStationaryResourceStorage();
	//TODO Check if required. Need for resourcefilter?
	void Init(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight, const ATileGridInterface* InStoragePosition);
	void Init(const float InMaxWeight, const ATileGridInterface* InStoragePosition);
	UPROPERTY()
	const ATileGridInterface* StoragePosition;

	/**
	 * @brief Tries to reserve the requested resources and removes the resources it was able to reserve from [Resources]
	 * @return A Ticket to retrieve the resources later
	 */
	//UResourceRetrievalTicket* ReserveResources(UResourcePackage* Resources); TODO Deprecated

	TTuple<UResourceRetrievalTicket*, uint32> TrySupply(UResourcePackage* ResourcesRequested, uint32 TransportableWeight, uint32 CurWeight, const TArray<const UResourcePackage*>& LockedResources);

	UResourcePackage* Retrieve(const UResourceRetrievalTicket* RetrievalTicket);
	void ReleaseResources(const UResourceRetrievalTicket* ResourceRetrievalTicket);

	virtual bool CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual bool CanAfford(const UResourceAmount* ResourceAmount) override;

	void AddObserver(FResourceStorageObserver* Observer);
	void RemoveObserver(FResourceStorageObserver* Observer);
	
	virtual const ATileGridInterface* GetTaskTile() const override;

private:
	UPROPERTY()
	TMap<EResourceType, uint32> AvailableResources;
	UPROPERTY()
	TMap<UResourceRetrievalTicket*, FReservationEntry> Reservations;

};