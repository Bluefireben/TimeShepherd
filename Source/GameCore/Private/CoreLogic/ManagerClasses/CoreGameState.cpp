// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/ManagerClasses/CoreGameState.h"

ACoreGameState::ACoreGameState()
{

}

void ACoreGameState::HandleBeginPlay()
{
	CurrentCity = NewObject<UCity>(GetWorld());
	Super::HandleBeginPlay();
}
