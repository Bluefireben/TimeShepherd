#pragma once
#include "Interfaces/ObjectSelection.h"
#include "CoreLogic/City/City.h"
#include "CoreLogic/Villagers/VillagerBehaviour.h"
#include "CoreLogic/Villagers/VillagerProperties.h"
#include "CoreLogic/Villagers/VillagerTask.h"
#include "Construction/Interfaces/TimeComponent.h"
#include "Villager.generated.h"


UCLASS(Blueprintable)
class GAMECORE_API AVillager final : public APawn, public ISelectable
{
	GENERATED_BODY()

public:
	AVillager();

	UFUNCTION(BlueprintCallable)
	virtual UUIData* GetInfo() override;

	FORCEINLINE ATileGridInterface* GetCurrentTile() const { return CurrentTile; }

	//Task Management
	void ForceAssignTask(const FVillagerTask& Task, const TArray<ATileGridInterface*>& Path);
	void TaskComplete();

	void IncreaseFrustration(const uint16 Amount);
	FORCEINLINE uint16 GetHappiness() const { return VillagerProperties.Happiness; }
	FORCEINLINE uint16 GetWeightCarried() const { return VillagerProperties.CurrentWeightCarried; }
	FORCEINLINE uint16 GetFrustration() const { return Frustration; }

private:
	FVillagerProperties VillagerProperties;
	FVillagerBehaviour Behaviour;
	UPROPERTY()
	TObjectPtr<UCity> City;

	//Pathfinding
	UPROPERTY()
	TArray<TObjectPtr<ATileGridInterface>> CurrentPath; //Stack of PathTiles (final target is first entry)
	UPROPERTY()
	TObjectPtr<ATileGridInterface> CurrentTile;
	FVector CurrentTargetPos; // 2 * CurrentPath.Pop() - CurLocation = next tileborder (if curloc is tileborder)

	//Task Management
	FVillagerTask CurrentTask;
	TMap<ETaskType, int8> TaskPriorityMap;

	UPROPERTY()
	uint16 Belief;

	UPROPERTY()
	uint16 Frustration;

	bool IsSleeping;

	void MoveTowards(FVector Target, float DeltaTime);
	void VerifyPath(ATileGridInterface* RemovedTile);
	virtual void Tick(const float DeltaSeconds) override;
};



UCLASS(BlueprintType)
class GAMECORE_API UVillagerInfo : public UGeneralObjectInfo
{
	GENERATED_BODY()

public:
	UVillagerInfo();
	//TODO Implement
};