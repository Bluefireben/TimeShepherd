#pragma once
#include "CoreMinimal.h"
#include "BuildingAssets/RoadData.h"
#include "CoreLogic/City/City.h"
#include "WorldGridSubsystem.h"
#include "Setup.generated.h"

class UBuildingFactory;

UCLASS(BlueprintType, Blueprintable)
class USetup : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	//Two Buildings, connected by 1 road
	UFUNCTION(BlueprintCallable)
	void BasicSetup();

private:
	UPROPERTY()
	UCity* City;

	UPROPERTY()
	UBuildingFactory* BuildingFactory;

	void PreSetup();

	ABuilding* PlaceBuilding(const UBuildingData* BuildingData, AGridHex* CenterHex) const;

	ARoadTile* PlaceRoad(AGridHex* TargetHex, uint8 RoadLevel) const;

	void SetCamera(const FVector& Position, const FRotator& Rotation);

	TArray<AGridHex*> GetClockTowerHexes(const FHexGridArea& Hexes);
};