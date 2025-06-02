// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"

#include "BuildingAssets/BuildingData.h"
#include "BuildingAssets/RoadData.h"
#include "RecipeAssets/RecipeData.h"
#include "Enums/ConstructionEnums.h"
#include "AssetDirectory.generated.h"

constexpr auto AssetDirectoryPath = TEXT("/Game/AssetDirectory"); //TODO Move into path object storing all relevant paths, editable in editor

UCLASS()
class ASSETS_API UAssetDirectory : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TMap<EBuildingType, UBuildingData*> BuildingDictionary;

	UPROPERTY(EditAnywhere)
	TMap<uint8, URoadData*> RoadDictionary; //Maps road level to RoadData

	UPROPERTY(EditAnywhere)
	TMap<ERecipeType, URecipeData*> RecipeDictionary;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* ValidPlacementMaterial;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* InvalidPlacementMaterial;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> PreviewConnectionPieceMeshes;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> FinishedConnectionPieceMeshes;
};
