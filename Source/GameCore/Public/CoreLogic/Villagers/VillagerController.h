// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "VillagerController.generated.h"

UCLASS()
class GAMECORE_API AVillagerController : public AAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AVillagerController(const FObjectInitializer& ObjectInitializer);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
