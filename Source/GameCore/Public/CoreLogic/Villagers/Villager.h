#pragma once
#include "VillagerController.h"
#include "Interfaces/ObjectSelection.h"
#include "CoreLogic/City/City.h"
#include "CoreLogic/Villagers/VillagerBehaviour.h"
#include "CoreLogic/Villagers/VillagerProperties.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Villager.generated.h"


class UTaskWrapper;

struct FVillagerSpawnParams
{
	//TODO Name, visuals, etc.
};

UCLASS(Blueprintable)
class GAMECORE_API AVillager final : public APawn
{
	GENERATED_BODY()

public:
	AVillager();

	void Init(const ATileGridInterface* InitialTile, const FVillagerSpawnParams& SpawnParams);

	UFUNCTION(BlueprintCallable)
	virtual UUIData* GetInfo();

	FORCEINLINE const ATileGridInterface* GetCurrentTile() const { return CurrentTile; }

	void AddResources(const UResourcePackage* Resources) const;

	//Task Management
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
	UPROPERTY()
	UResourcePackage* TransportedResources; //TODO Init on creation

	//Pathfinding
	UPROPERTY()
	TArray<TObjectPtr<ATileGridInterface>> CurrentPath; //Stack of PathTiles (final target is first entry)
	UPROPERTY()
	const ATileGridInterface* CurrentTile;
	FVector CurrentTargetPos; // 2 * CurrentPath.Pop() - CurLocation = next tileborder (if curloc is tileborder)
	//Task Management
	UPROPERTY()
	UTaskBase* CurrentTask;

	UPROPERTY()
	uint16 Belief;

	UPROPERTY()
	uint16 Frustration;


	UPROPERTY()
	UFloatingPawnMovement* MovementComponent;
	UPROPERTY()
	AVillagerController* AIController;

	bool IsSleeping;

	void VerifyPath(ATileGridInterface* RemovedTile);
	void SetTask(USimpleTask* Task);
	void PerformTaskStep();

	void OrderTargets(TArray<const ATileGridInterface*>& Targets);

	
	void PerformTask();

	virtual void Tick(const float DeltaSeconds) override;

	friend class AVillagerController;
};



UCLASS(BlueprintType)
class GAMECORE_API UVillagerInfo : public UGeneralObjectInfo
{
	GENERATED_BODY()

public:
	UVillagerInfo();
	//TODO Implement
};