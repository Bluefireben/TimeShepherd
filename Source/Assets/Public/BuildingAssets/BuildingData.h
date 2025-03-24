// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "ConstructableData.h"

#include "Enums/ConstructionEnums.h"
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
	UStaticMesh* PreviewTexture;

	UPROPERTY(EditAnywhere)
	UStaticMesh* FinalTexture;
};
