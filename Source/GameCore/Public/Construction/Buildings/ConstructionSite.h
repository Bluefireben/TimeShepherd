#pragma once

#include "BuildingBase.h"
#include "CoreLogic/City/Tasks/TaskBuilding.h"
#include "CoreLogic/Resources/ResourceStorageComponent.h"
#include "CoreLogic/Resources/ResourceStorages.h"
#include "Interfaces/ObjectSelection.h"
#include "ConstructionSite.generated.h"

class UConstructionTaskWrapper;
class UCity;
class ABuildingTile;

UCLASS()
class AConstructionSite : public ABuildingBase, public ITaskBuilding
{
	GENERATED_BODY()

public:
	AConstructionSite();
	void Init(UBuildingData* InBuildingData, ERelativePosition InFacingDirection);

	virtual UUIData* GetInterface() override;
	
	void Destroy(); //Manual Destruction
	virtual void Destroyed() override; //Soundeffect and immediate reaction
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; //Cleanup

	//ITaskBuilding
	virtual ATileGridInterface* GetTaskTile() const override;

	UStationaryResourceStorage* GetResourceStorage() const;

private:
	UPROPERTY()
	uint16 ConstructionTicksRemaining;

	UPROPERTY()
	TObjectPtr<UBuildingData> BuildingData;

	UPROPERTY()
	TObjectPtr<UConstructionTaskWrapper> ConstructionTask;

	UPROPERTY()
	UStaticMesh* BuildingMesh;

	//Components
	UPROPERTY()
	UResourceStorageComponent* ResourceStorageComponent;

	void PlaceBuilding();

	friend class UConstructionSiteUIInterface;
};
