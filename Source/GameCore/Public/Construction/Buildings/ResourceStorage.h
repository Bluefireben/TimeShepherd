#pragma once
#include "Building.h"
#include "CoreLogic/Resources/ResourceStorageComponent.h"
#include "ResourceStorage.generated.h"

UCLASS()
class AResourceStorageBuilding : public ABuilding
{
	GENERATED_BODY()
public:
	AResourceStorageBuilding();

	void Init(const uint32 MaxWeight);
	virtual UUIData* GetInfo() const override;
	
private:
	UPROPERTY()
	UResourceStorageComponent* ResourceStorageComponent;


	void DEBUG_AddResources();
};
