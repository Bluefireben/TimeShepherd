#pragma once

#include "CoreMinimal.h"
#include "TimeCrystal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "ClockCore.generated.h"

UCLASS()
class AClockCore : public AActor
{
	GENERATED_BODY()

public:
	AClockCore();

	void Init(const FTimeCrystal& InTimeCrystal);

	float GetRange() const;
	void SetPercentageUsage(const float NewPercentageUsage);
	FORCEINLINE UStaticMeshComponent* GetRangeMesh() const { return RangeMesh; }
	//TODO Make private?
	float PercentageUsage; //Between 0 and 1

private:
	FTimeCrystal TimeCrystal;
	UPROPERTY()
	UStaticMeshComponent* RangeMesh;
};
