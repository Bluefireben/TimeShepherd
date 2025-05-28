// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/ObjectSelection.h"
#include "ConstructionSiteUIInterface.generated.h"

class AConstructionSite;
/**
 *
 */

UCLASS()
class GAMECORE_API UConstructionSiteUIInterface : public UGeneralObjectInfo
{
	GENERATED_BODY()
public:
	void Init(const AConstructionSite* InViewedConstructionSite);

	UFUNCTION(BlueprintCallable)
	void FinishBuildingDEBUG() const;
	UFUNCTION(BlueprintCallable)
	void DestroyObject() const;

private:
	UPROPERTY()
	AConstructionSite* ViewedConstructionSite;

	//TODO Initialize/Cache pointers
};
