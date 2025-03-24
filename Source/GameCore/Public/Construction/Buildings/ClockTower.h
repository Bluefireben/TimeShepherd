#pragma once
#include "CoreLogic/Craftables/ClockCore.h"
#include "GridHex.h"
#include "ClockTower.generated.h"

class ABuilding;
class AVillager;
class UCity;

USTRUCT()
struct FGridSquareDistanceMap
{
	GENERATED_BODY()
	UPROPERTY()
	TMap<AGridHex*, float> GridSquareDistances;
};

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSpeedOfTimeChanged, const FGuid, const float)

UCLASS()
class AClockTower : public AActor
{
	GENERATED_BODY()

public:
	AClockTower();

	void SetClockCoreSlots(const int NewSlotAmount);
	void SelectClockCore(AClockCore* ClockCore, const int Index);
	void SubscribeToOnSpeedOfTimeChanged(const TMulticastDelegate<void(const FGuid, const float)>::FDelegate&& Delegate);

	/// @param ClockCore
	/// @param NewUsage Percentage Usage between 0 and 1
	void OnModifyUsage(AClockCore* ClockCore, const float NewUsage);

	FORCEINLINE TArray<AVillager*> GetVillagers() const { return CityVillagers; }

	void Pray(const uint16 Belief);

private:
	UPROPERTY()
	TObjectPtr<UCity> City;

	UPROPERTY()
	TArray<AClockCore*> ClockCores;

	float CurMaxRange;

	FGridSquareDistanceMap ReachableGridSquares; //Cache for easy access when RangeChanges occur

	UPROPERTY()
	TMap<AClockCore*, FGridSquareDistanceMap> AffectedGridSquares; //ClockCore, GridSquares affected by that core, Their Distance

	TMap<ABuilding*, float> Buildings;

	virtual void Tick(float DeltaSeconds) override;

	//City
	UPROPERTY()
	TArray<TObjectPtr<AVillager>> CityVillagers;

	FOnSpeedOfTimeChanged OnSpeedOfTimeChanged;
};
