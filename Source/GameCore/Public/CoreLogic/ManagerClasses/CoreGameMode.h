// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameFramework/GameModeBase.h"
#include "CoreMinimal.h"

#include "Construction/ConstructionManager.h"
#include "Enums/ConstructionEnums.h"
#include "CoreGameMode.generated.h"

/**
 *
 */

UCLASS(Blueprintable)
class GAMECORE_API ACoreGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ACoreGameMode();
	virtual ~ACoreGameMode() override = default;

	//UFUNCTION(BlueprintCallable, Category="Grid") TODO?
	void GenerateHexes(FIntVector2 CenterIndex) const; //TODO Put Elsewhere, AGameModeBase only instanced on server?

	UFUNCTION(BlueprintCallable, Category="PlayerProperties")
	UConstructionManager* GetConstructionManager() const;

	UFUNCTION(BlueprintCallable, Category="PlayerProperties")
	UCity* GetCurrentCity() const; //TODO Needed?

	UFUNCTION(BlueprintCallable, Category="PlayerProperties")
	void SetCurrentCity(UObject* NewCity) const; //TODO Needed? If yes convert to ACity*

	UFUNCTION(BlueprintNativeEvent, Category="Events", DisplayName="StartPlay")
	void StartPlayEvent();

	virtual void StartPlay() override;

private:
	void GenerateWorld();
};
