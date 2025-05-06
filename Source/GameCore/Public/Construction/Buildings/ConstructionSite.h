#pragma once

#include "ABuildingBase.h"
#include "Interfaces/ObjectSelection.h"
#include "Stubs/BuildingStub.h"
#include "ConstructionSite.generated.h"
//TODO Includes IWYN

class UCity;
class ABuildingTile;

UCLASS()
class AConstructionSite : public ABuildingBase
{
	GENERATED_BODY()

public:
	AConstructionSite();
	void Init(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UBuildingData* InBuildingData, UCity* InCity, ERelativePosition
	          InFacingDirection);

	virtual UUIData* GetInfo() override;
	void Destroy(); //Manual Destruction
	virtual void Destroyed() override; //Soundeffect and immediate reaction
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; //Cleanup

private:
	UPROPERTY()
	TArray<ABuildingTile*> BuildingTiles;

	UPROPERTY()
	TObjectPtr<UBuildingData> BuildingData;

	UPROPERTY()
	UStaticMesh* BuildingMesh;

	UPROPERTY()
	TArray<AGridHex*> Hexes;

	void PlaceBuilding();
};



UCLASS(BlueprintType)
class GAMECORE_API UConstructionSiteInfo : public UGeneralObjectInfo
{
	GENERATED_BODY()

public:
	UConstructionSiteInfo();
	//TODO Implement
	UPROPERTY(BlueprintReadOnly)
	int RemainingTime;

	//TArray<AVillager*>* Workers; //Pointer to internal TArray to display changes when workers arrive/leave
};