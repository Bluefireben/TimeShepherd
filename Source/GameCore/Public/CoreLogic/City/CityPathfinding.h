#pragma once

#include "CityPathfinding.generated.h"

class ATileGridInterface;
class AWorkBuilding;

UCLASS()
class UCityPathfinding : public UObject
{
	GENERATED_BODY()
public:
	/**
 * @brief Calculates a path between two tiles using A*. If no path is found an empty array is returned
 * @return The Path as a stack, with the next tile on top and the final tile (the [End] tile) on bottom
 */
	static TArray<ATileGridInterface*> GetPath(ATileGridInterface* Start, const ATileGridInterface* Target);
	/**
	 *
	 * @param Start WorkBuilding to start searching from
	 * @return All Workbuildings
	 */
	static TArray<AWorkBuilding*> FindConnectedWorkBuildings(const AWorkBuilding* Start);


private:
	//Resets the G and H Values of all Tiles reachable from the StartTile
	static void FlushGrid(ATileGridInterface* StartTile);
	
};
