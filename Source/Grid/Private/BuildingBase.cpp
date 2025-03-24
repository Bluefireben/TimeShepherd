// Fill out your copyright notice in the Description page of Project Settings.


#include "BuildingBase.h"


// Sets default values
ABuildingBase::ABuildingBase()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

TArray<ATile*> ABuildingBase::GetPath(const ABuildingBase* Target) const
{
	if(!RoutingTable.Contains(Target)) return {};
	return RoutingTable[Target];
}

// Called when the game starts or when spawned
void ABuildingBase::BeginPlay()
{
	Super::BeginPlay();

}

