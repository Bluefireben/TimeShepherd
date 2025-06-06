#pragma once
#include "Resources/ResourceAmount.h"
#include "ResourceRetrievalTicket.generated.h"

class ATileGridInterface;
class UResourcePackage;
class UResourceStorage;
class UStationaryResourceStorage;

UCLASS()
class GAMECORE_API UResourceRetrievalTicket : public UObject
{
	GENERATED_BODY()
public:
	void Init(const ATileGridInterface* InStoragePosition, UStationaryResourceStorage* InSource);

	UPROPERTY()
	const ATileGridInterface* StoragePosition;
	UPROPERTY()
	UResourcePackage* StoredResources;

	UPROPERTY()
	UStationaryResourceStorage* Source;

	void Fill(UResourcePackage* Package);
	void Retrieve(UResourceStorage* ContainerToFillInto); //TODO Validate at extraction point? (Same Storage, same tile etc.)
	void ReleaseResources();
	void DeleteResources();
	const ATileGridInterface* GetTargetTile() const;
};