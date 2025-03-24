// Fill out your copyright notice in the Description page of Project Settings.

#include "CoreLogic/ManagerClasses/CoreGameMode.h"
#include "Engine/World.h"

#include "CoreLogic/ManagerClasses/CoreGameState.h"
#include "WorldGridSubsystem.h"
#include "Construction/ConstructionManager.h"
#include "CommonUtil/CustomLogs.h"

ACoreGameMode::ACoreGameMode()
{
	GameStateClass = ACoreGameState::StaticClass();
}

void ACoreGameMode::GenerateHexes(const FIntVector2 CenterIndex) const
{
	UE_LOG(LogTemp, Warning, TEXT("Was here2"))
	const auto World = GetWorld();
	checkf(World, TEXT("No world available when generating hexes"))
	const auto WorldGenerationSubsystem = World->GetSubsystem<UWorldGridSubsystem>();
	WorldGenerationSubsystem->GenerateGridArea(CenterIndex);
}

UConstructionManager* ACoreGameMode::GetConstructionManager() const
{
	checkf(GetGameState<ACoreGameState>()->CurrentCity, TEXT("Current city is invalid"))
	return UConstructionManager::GetConstructionManager(GetGameState<ACoreGameState>()->CurrentCity);
}

UCity* ACoreGameMode::GetCurrentCity() const
{
	return GetGameState<ACoreGameState>()->CurrentCity;
}

void ACoreGameMode::SetCurrentCity(UObject* NewCity) const
{
	if (auto VerifiedCity = Cast<UCity>(NewCity))
		GetGameState<ACoreGameState>()->CurrentCity = VerifiedCity;
}

void ACoreGameMode::StartPlayEvent_Implementation()
{
	LOG(LogCycleCore, Display, "StartPlayEvent default implementation called")
}

void ACoreGameMode::StartPlay()
{
	UE_LOG(LogTemp, Warning, TEXT("Was here3"))
	GameState->HandleBeginPlay();
	GenerateWorld();
	StartPlayEvent();
}

void ACoreGameMode::GenerateWorld()
{
	GenerateHexes({40, 40});
}
