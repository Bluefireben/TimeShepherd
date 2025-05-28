// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/DebugComponent.h"


// Sets default values for this component's properties
UDebugComponent::UDebugComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UDebugComponent::Init(UStaticMeshComponent* StaticMeshComponent)
{
	//TODO Decide for GameTraceChannel
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel3, ECR_Block);
}


// Called when the game starts
void UDebugComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UDebugComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

