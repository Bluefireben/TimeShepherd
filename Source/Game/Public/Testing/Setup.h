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

	ABuilding* PlaceBuilding(EConstructableType ConstructableType, const FVector& MeshCenter, TArray<AGridHex*>& Hexes);

	ARoadTile* PlaceRoad(AGridHex* TargetHex, URoadData* RoadData) const;

	FVector CalculateCenter(const TArray<AGridHex*>& Hexes);
	void SetCamera(const FVector& Position, const FRotator& Rotation);

	TArray<AGridHex*> GetClockTowerHexes(const FHexGridArea& Hexes);
};