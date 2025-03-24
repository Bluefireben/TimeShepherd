// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BuildingBase.generated.h"

class ATile;

/// Base class for buildings, used for pathfinding
UCLASS()
class GRID_API ABuildingBase : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABuildingBase();

	TArray<ATile*> GetPath(const ABuildingBase* Target) const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	TMap<ABuildingBase*, TArray<ATile*>> RoutingTable; //Maps target to path
private:
};
