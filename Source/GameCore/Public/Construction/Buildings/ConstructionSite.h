#pragma once

#include "DataStructures/Matrix.h"
#include "Interfaces/ISelectable.h"
#include "Stubs/BuildingStub.h"
#include "ConstructionSite.generated.h"
//TODO Includes IWYN

class UCity;
class ABuildingTile;

UCLASS()
class AConstructionSite : public AActor, public ISelectable
{
	GENERATED_BODY()

public:
	AConstructionSite();
	void Init(const TArray<ABuildingTile*>& InOwnTiles, const ABuildingStub* InBuildingStub, UCity* InCity);
	void StoreHexes(const TArray<AGridHex*>& InHexes);

	virtual UUIData* GetInfo() override;

	TArray<ATile*> GetTiles() const;
	void Destroy();

private:
	UPROPERTY()
	TArray<ABuildingTile*> OwnTiles;

	UPROPERTY()
	TObjectPtr<UBuildingData> BuildingData;

	UPROPERTY()
	TObjectPtr<UCity> City;

	UPROPERTY()
	UStaticMesh* BuildingMesh;

	UPROPERTY()
	TArray<AGridHex*> Hexes;

	void PlaceBuilding(); //TODO Place back in private section after testing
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