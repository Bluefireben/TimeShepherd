#pragma once
#include "Building.h"
#include "DistributionHandler.h"
#include "CoreLogic/Villagers/VillagerTask.h"
#include "RecipeAssets/RecipeData.h"
#include "WorkBuilding.generated.h"

class AVillager;

UCLASS()
class AWorkBuilding : public ABuilding
{
	GENERATED_BODY()

public:
	AWorkBuilding();
	virtual bool Enter(AVillager* Villager) override;
	virtual void Exit(AVillager* Villager) override;

	FORCEINLINE uint8 GetPriority() const { return Priority; }

	//Returns a mapping of ResourceTypes to their respective turnover
	//Negative numbers represent consumption
	//Positive represent production
	TMap<EResourceType, int32> GetResourceTurnover() const;
	void ReserveProduction(const TMap<AWorkBuilding*, TTuple<EResourceType, float>>& ReservedProduction);

private:
	FVillagerTask* CurrentTask;
	float CurrentEfficiency;
	uint8 Priority;

	//TODO Find better name for DistributionHandler
	FDistributionHandler ResourceDistributionHandler; //Everything concerning resource distribution and acquisition

	virtual void Tick(const float DeltaSeconds) override;

	void SelectTask(FVillagerTask* Task);
	void RecalculateEfficiency();
};



UCLASS(BlueprintType)
class GAMECORE_API UWorkBuildingInfo : public UBuildingInfo
{
	GENERATED_BODY()

public:
	UWorkBuildingInfo();

	UPROPERTY(BlueprintReadOnly)
	int RecipeSlots;

	UPROPERTY(BlueprintReadOnly)
	TArray<URecipeData*> ActiveRecipes; //0 = top, n = bottom

	UPROPERTY(BlueprintReadOnly)
	TArray<URecipeData*> AvailableRecipes;

	TArray<AVillager*>* Workers; //Ptr to array so changes to origin are shown in UI
};