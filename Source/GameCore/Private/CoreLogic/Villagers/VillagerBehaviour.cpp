// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/Villagers/VillagerBehaviour.h"
#include "GridHex.h"

FVillagerBehaviour::FVillagerBehaviour()
{
	CurrentTile = nullptr;
	LastDirection = EDirection::Vertical;
	CurrentSpeed = 0;
}

void FVillagerBehaviour::MoveStep()
{
	FVector MoveVector = LastDirection == EDirection::Horizontal ? FVector(1, 0, 0) : FVector(0, 1, 0);
	MoveVector *= CurrentSpeed;

	//TODO Move with movevector
	if (1) //TODO reached destination
	{
		if (!CurrentPath.IsEmpty())
		{
			SetNextNodePosition();
			return;
		}
		//TODO Enter Building etc.
	}
}

void FVillagerBehaviour::SetNextNodePosition()
{
	//TODO
	/*
	if (CurrentPath.IsEmpty()) return;
	FVector CurPos;
	const auto NextTile = CurrentPath.Pop();
	//Difference in Y value greater than 0.001 => Not in the same row according for floating point inaccuracies
	const auto NextDirection = FMath::Abs(CurrentTile->GetActorLocation().Y - NextTile->GetActorLocation().Y) > 0.001
		                           ? EDirection::Vertical
		                           : EDirection::Horizontal;
	if (LastDirection != NextDirection)
	{
		const FVector DirectionVector = NextDirection == EDirection::Horizontal
			                                ? FVector(0, HexSize, 0)
			                                : FVector(HexSize, 0, 0);
		NextPathNodePosition = CurPos + DirectionVector * FMath::RandRange(0.1, 0.9);
		CurrentPath.Push(NextTile);
	}
	else
	{
		// Get halfway point between the centers => start of the next tile
		NextPathNodePosition = CurrentTile->GetActorLocation() + 0.5 * (NextTile->GetActorLocation() - CurrentTile->GetActorLocation());
		CurrentTile = NextTile;
		CurrentSpeed = NextTile->GetTraverseCost(); //TODO convert cost to speed, plan things out with time mods as well
	}
	LastDirection = NextDirection;
	*/
}
