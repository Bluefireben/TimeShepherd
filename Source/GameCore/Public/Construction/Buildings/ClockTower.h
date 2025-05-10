#pragma once
#include "Building.h"
#include "CoreLogic/Craftables/ClockCore.h"
#include "GridHex.h"
#include "ClockTower.generated.h"

class AVillager;
class UCity;

USTRUCT()
struct FDistanceCategory
{
	FDistanceCategory() = default;
	FDistanceCategory(const FDistanceCategory* InPreviousCategory, TArray<AGridHex*> Hexes) : PreviousCategory(InPreviousCategory)
	{}
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<AGridHex*> Hexes;

	UPROPERTY()
	TArray<ABuilding*> Buildings;

	const FDistanceCategory* PreviousCategory;

	FDistanceCategory GetNextCategory();
};


DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSpeedOfTimeChanged, const FGuid, const float)

UCLASS()
class AClockTower : public ABuilding
{
	GENERATED_BODY()

public:
	AClockTower();

	void SetClockCoreSlots(const int NewSlotAmount);
	void SelectClockCore(AClockCore* ClockCore, const int Index, uint8 PercentUsage);
	void SubscribeToOnSpeedOfTimeChanged(const TMulticastDelegate<void(const FGuid, const float)>::FDelegate&& Delegate);

	void ApplyClockCore(const AClockCore* ClockCore, uint8 TargetRange);

	FORCEINLINE TArray<AVillager*> GetVillagers() const { return CityVillagers; }

	void Pray(const uint16 Belief);

	virtual void BeginDestroy() override;

private:
	UPROPERTY()
	TArray<AClockCore*> ClockCores;
	
	TSortedMap<uint8, FDistanceCategory> HexDistances; //Distance -> Hexes at that distance

	UPROPERTY()
	TMap<uint8, ABuilding*> Buildings; //BuildingPtr -> Distance (MaxDistance)

	virtual void Tick(float DeltaSeconds) override;

	//City
	UPROPERTY()
	TArray<TObjectPtr<AVillager>> CityVillagers;

	FOnSpeedOfTimeChanged OnSpeedOfTimeChanged;

	void InitHexDistances(const uint8 Range);
	void UpdateHexDistances(const uint8 NewRange); //TODO Allow downsizing?
};
