#pragma once
#include "Building.h"
#include "CoreLogic/Craftables/ClockCore.h"
#include "GridHex.h"
#include "ClockTower.generated.h"

class UTimeComponent;
class AVillager;
class UCity;

USTRUCT()
struct FDistanceCategory
{
	FDistanceCategory() = default;
	FDistanceCategory(const TArray<AGridHex*>& InHexes, const FDistanceCategory* InPreviousCategory)
		: Hexes(InHexes), PreviousCategory(InPreviousCategory)
	{}
	GENERATED_BODY()

	UPROPERTY()
	TArray<AGridHex*> Hexes;

	UPROPERTY()
	TArray<UTimeComponent*> TimeComponents;

	const FDistanceCategory* PreviousCategory;

	void AddTimeComponent(UTimeComponent* TimeComponent) {TimeComponents.Add(TimeComponent);}
	FDistanceCategory GetNextCategory();
};

UCLASS()
class AClockTower : public ABuilding
{
	GENERATED_BODY()

public:
	AClockTower();

	virtual void InitBase(const TArray<ABuildingTile*>& InTiles, const TArray<AGridHex*>& InHexes, UCity* InCity) override;
	void SetClockCoreSlots(const int NewSlotAmount);
	void SelectClockCore(AClockCore* ClockCore, const int Index, uint8 PercentUsage);

	void ApplyClockCore(const AClockCore* ClockCore, uint8 TargetRange);

	FORCEINLINE TArray<AVillager*> GetVillagers() const { return CityVillagers; }

	void Pray(const uint16 Belief);

	virtual void BeginDestroy() override;
	TArray<ABuildingTile*> GetEntryPoints() const;
	void RegisterTimeComponent(UTimeComponent* ObjectTimeComponent, TArray<AGridHex*> ObjectHexes);
	void SweepSetActive();

private:
	UPROPERTY()
	TArray<AClockCore*> ClockCores;

	TArray<FDistanceCategory> DistanceCategories; //Index -> Distance

	virtual void Tick(float DeltaSeconds) override;

	//City
	UPROPERTY()
	TArray<TObjectPtr<AVillager>> CityVillagers;

	void InitHexDistances(const uint8 Range);
	void UpdateHexDistances(const uint8 NewRange); //TODO Allow downsizing?
};
