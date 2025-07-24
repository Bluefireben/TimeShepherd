// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/Villagers/VillagerController.h"

#include "CoreLogic/Villagers/Villager.h"


// Sets default values
AVillagerController::AVillagerController(const FObjectInitializer& ObjectInitializer)
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AVillagerController::BeginPlay()
{
	Super::BeginPlay();
}

void AVillagerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (AVillager* Villager = Cast<AVillager>(InPawn))
	{
		Villager->AIController = this;
	}
}

// Called every frame
void AVillagerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurPath.IsEmpty()) return;
	const auto Villager = GetPawn();
	if (!Villager) return;

	if (FVector::DistSquared(Villager->GetActorLocation(), CurrentTarget) < FMath::Square(AcceptanceRadius))
	{ //Arrived at the current target
		CurPath.Pop();

		if (CurPath.IsEmpty())
		{
			OnArrival.Execute();
			StopMovement();
			return;
		}
		CurrentTarget = (*CurPath.Peek())->GetActorLocation();
	}
	
	MoveToLocation(CurrentTarget, -1, true, false); //TODO Tweak acceptance radius?
}

void AVillagerController::SetPath(const TArray<const ATileGridInterface*>& Path)
{
	for (const auto Tile : Path)
	{
		CurPath.Enqueue(Tile);
	}
}


void AVillagerController::StopMovement()
{
	Super::StopMovement();
	CurPath.Empty();
}

