// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "TileGridInterface.h"
#include "VillagerController.generated.h"

UCLASS()
class GAMECORE_API AVillagerController : public AAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AVillagerController(const FObjectInitializer& ObjectInitializer);

	FSimpleDelegate OnArrival;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	TQueue<const ATileGridInterface*> CurPath;
	FVector CurrentTarget;
	float AcceptanceRadius = 50;
	virtual void OnPossess(APawn* InPawn) override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void SetPath(const TArray<const ATileGridInterface*>& Path);

	virtual void StopMovement() override;
};
