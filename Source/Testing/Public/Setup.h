#pragma once
#include "CoreMinimal.h"
#include "BuildingAssets/RoadData.h"
#include "CoreLogic/City/City.h"

class FSetup
{
public:
	//Two Buildings, connected by 1 road
	static void BasicSetup();

private:
	inline static UCity* City = nullptr;

	static void PreSetup();

	static ABuilding* PlaceBuilding(EConstructableType ConstructableType, const FVector& MeshCenter, TArray<AGridHex*>& Hexes);
	static ARoadTile* PlaceRoad(AGridHex* TargetHex, URoadData* RoadData);

	static FVector CalculateCenter(const TArray<AGridHex*>& Hexes);
	static void SetCamera(const FVector& Position, const FRotator& Rotation);
};
