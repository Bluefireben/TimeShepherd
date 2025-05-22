#pragma once

#include "CoreMinimal.h"
#include "TimeCrystal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "ClockCore.generated.h"

UCLASS()
class AClockCore : public AActor //TODO Not an actor
{
	GENERATED_BODY()

public:
	AClockCore();

	void Init(const FTimeCrystal& InTimeCrystal);
	const float* GetTimeFlow() const;

private:
	FTimeCrystal TimeCrystal; //TODO UObjectPtr

	UPROPERTY()
	uint8 MaxRange;

	UPROPERTY()
	uint8 CurRange;

	friend class AClockTower;
};
