#pragma once
#include "CoreLogic/Craftables/ClockCore.h"
#include "GridHex.h"
#include "ClockTower.generated.h"

class ABuilding;
class AVillager;
class UCity;

USTRUCT()
struct FHexDistanceCategory
{
	FHexDistanceCategory(const FHexDistanceCategory* InPreviousCategory, TArray<AGridHex*> Hexes) : PreviousCategory(InPreviousCategory)
	{}
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<AGridHex*> Hexes;

	const FHexDistanceCategory* PreviousCategory;

	FHexDistanceCategory GetNextCategory();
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
	
	TMap<uint8, FHexDistanceCategory> HexDistances; //Distance -> Hexes at that distance

	float CurMaxRange;

	TMap<ABuilding*, float> Buildings;

	virtual void Tick(float DeltaSeconds) override;

	//City
	UPROPERTY()
	TArray<TObjectPtr<AVillager>> CityVillagers;

	FOnSpeedOfTimeChanged OnSpeedOfTimeChanged;
};
