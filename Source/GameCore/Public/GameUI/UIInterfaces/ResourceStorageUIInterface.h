#pragma once
#include "Construction/Buildings/ResourceStorage.h"
#include "Interfaces/ObjectSelection.h"
#include "ResourceStorageUIInterface.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnResourceAmountChanged, const UResourceAmount*, UpdatedResources);

UCLASS()
class UResourceStorageUIInterface : public UGeneralObjectInfo
{
	GENERATED_BODY()
public:
	void Init(AResourceStorageBuilding* ResourceStorageBuilding);

	UPROPERTY(BlueprintAssignable)
	FOnResourceAmountChanged OnResourceAmountChanged;
	
	UFUNCTION(BlueprintCallable)
	void DEBUG_AddResources();
private:
	UPROPERTY()
	AResourceStorageBuilding* ViewedResourceStorageBuilding;

	void NotifyResourceAmountChanged();
};
