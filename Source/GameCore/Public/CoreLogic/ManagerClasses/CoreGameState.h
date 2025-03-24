// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"

#include "CoreLogic/City/City.h"
#include "WorldTerrainMap.h"
#include "CoreGameState.generated.h"

/**
 *
 */
UENUM()
enum class EDifficulty //TODO Refactor into utility
{
	Easy,
	Medium,
	Hard
};

UCLASS(Blueprintable)
class GAMECORE_API ACoreGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ACoreGameState();
	virtual ~ACoreGameState() override = default;

	UPROPERTY(EditAnywhere, BlueprintReadWrite) //TODO Check what tags needed
	TObjectPtr<UCity> CurrentCity;

	UPROPERTY(VisibleAnywhere)
	EDifficulty Difficulty;

	FWorldTerrainMap WorldTerrainMap;

	virtual void HandleBeginPlay() override;
};
