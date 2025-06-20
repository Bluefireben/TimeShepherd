// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "ConstructableData.h"
#include "BuildingData.generated.h"

UCLASS(BlueprintType)
class ASSETS_API UBuildingData : public UConstructableData
{
	GENERATED_BODY()

public:
	//TODO Convert all into constructableData?
	UBuildingData();
	virtual ~UBuildingData() override = default;

	UPROPERTY(EditAnywhere)
	uint16 WorkTicksRequired;

	UPROPERTY(EditAnywhere)
	UStaticMesh* PreviewMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* ConstructionSiteMesh;

	UPROPERTY(EditAnywhere)
	UStaticMesh* FinalMesh;

	UPROPERTY(EditAnywhere, meta=(AllowedClasses= "/Script/GameCore.BuildingBase"))
	TSubclassOf<AActor> BuildingClass;
};
