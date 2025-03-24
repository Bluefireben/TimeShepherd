// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/ScriptInterface.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/HUD.h"
#include "GameHUD.generated.h"

/**
 *
 */

UCLASS(Blueprintable, BlueprintType)
class GAMECORE_API AGameHUD : public AHUD
{
	GENERATED_BODY()

public:
	// Blueprint exposed
	UFUNCTION(BlueprintCallable)
	void RegisterMenu(UUserWidget* Menu);

	UFUNCTION(BlueprintCallable)
	bool BringToFront(UUserWidget* Menu);

	UFUNCTION(BlueprintCallable)
	bool Close(UUserWidget* Menu);

	UFUNCTION(BlueprintCallable)
	bool CloseMostRecent();

private:
	UPROPERTY()
	TArray<UUserWidget*> OpenedMenus;

	void ReorderWidgets();
};