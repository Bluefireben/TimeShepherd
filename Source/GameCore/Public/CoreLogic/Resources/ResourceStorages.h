#pragma once
#include "Resources/ResourceAmount.h"
#include "ResourceRetrievalTicket.h"
#include "ResourceStorages.generated.h"

class ATileGridInterface;

class GAMECORE_API FResourceStorageObserver
{
public:
	virtual ~FResourceStorageObserver() = default;
	virtual void AddResources(const FResourcePackage& ResourcePackage) = 0;
	virtual void AddResources(const TTuple<EResourceType, uint32>& ResourceTuple) = 0;
	virtual void RemoveResources(const FResourcePackage& ResourcePackage) = 0;
	virtual void RemoveResources(const TTuple<EResourceType, uint32>& ResourceTuple) = 0;
	//TODO Check whether true virtual function is fine
};

USTRUCT(BlueprintType)
struct GAMECORE_API FResourceStorage : public FResourceAmount
{
	GENERATED_BODY()

	FResourceStorage();

	explicit FResourceStorage(const TArray<EResourceType>& InAllowedResourceTypes, const float InMaxWeight);

	TArray<EResourceType> AllowedResourceTypes;
	float CurrentWeight;
	float MaxWeight;

	FORCEINLINE float OpenWeight() const { return MaxWeight - CurrentWeight; }

	void SetAllowedResources(const TArray<EResourceType>& InAllowedResourceTypes);

	//ResourceFlow Management
	virtual bool CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple);
	virtual bool CanAfford(const FResourceAmount& ResourceAmount);
	FResourcePackage GetTransferableAmount(FResourceAmount& SourceToTakeFrom);

	//----------------------------Modification Functions----------------------------

	/**
	 * Inserts as many Resources from [PackageToTakeFrom] into this storage as possible and removes
	 * all added Resources from [PackageToTakeFrom]
	 * @param PackageToTakeFrom
	 * @return A package containing the amount of resources transferred
	 */
	FResourcePackage Transfer(FResourcePackage& PackageToTakeFrom);

protected:
	TArray<FResourceStorageObserver*> Observers;

	//Internal Modification Operations
	void operator-=(const TTuple<const EResourceType, const uint32> Amount);
	void operator-=(const FResourceAmount& OtherResourceAmount);
	void operator+=(const TTuple<EResourceType, uint32> ResourceTuple);
	void operator+=(FResourceAmount& OtherResourceAmount);
};

USTRUCT(BlueprintType)
struct GAMECORE_API FStationaryResourceStorage final : public FResourceStorage
{
	GENERATED_BODY()

	FStationaryResourceStorage();
	FStationaryResourceStorage(const TArray<EResourceType>& AllowedResourceTypes, const float MaxWeight,
	                           const ATileGridInterface* InStoragePosition);

	TMap<EResourceType, uint32> ReservedResources;
	UPROPERTY()
	const ATileGridInterface* StoragePosition;

	/**
	* @brief Tries to reserve the requested [ResourceTuple] and removes the resources it was able to reserve from the tuple
	* @return True, if all of the request could be reserved
	*/
	bool ReserveResourceTuple(TTuple<EResourceType, uint32>& ResourceTuple);

	/**
	 * @brief Tries to reserve the requested resources and removes the resources it was able to reserve from [Amount]
	 * @return A Ticket to retrieve the resources later
	 */
	FResourceRetrievalTicket ReserveResources(FResourcePackage& Resources);

	void Retrieve(const FResourceAmount& ResourcesToBeRetrieved); //TODO Convert to take ResourceRetrieval ticket?
	void ReleaseResources(FResourcePackage& Resources);

	virtual bool CanAfford(const TTuple<EResourceType, uint32>& ResourceTuple) override;
	virtual bool CanAfford(const FResourceAmount& ResourceAmount) override;

	void AddObserver(FResourceStorageObserver* Observer);
	void RemoveObserver(FResourceStorageObserver* Observer);
};