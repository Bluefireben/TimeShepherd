// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"

#include "BuildingAssets/BuildingData.h"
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
	TMap<EConstructableType, UConstructableData*> ConstructableDictionary;

	UPROPERTY(EditAnywhere)
	TMap<ERoadType, UStaticMesh*> RoadTypePreviewMeshes;

	UPROPERTY(EditAnywhere)
	TMap<ERoadType, UStaticMesh*> RoadTypeFinalMeshes;

	UPROPERTY(EditAnywhere)
	TMap<ERecipeType, URecipeData*> RecipeDictionary;

	UPROPERTY(EditAnywhere)
	TMap<EConstructableType, UStaticMesh*> ConstructionSiteMeshes;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* ValidPlacementMaterial;

	UPROPERTY(EditAnywhere)
	UMaterialInterface* InvalidPlacementMaterial;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> PreviewConnectionPieceMeshes;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> FinishedConnectionPieceMeshes;
};
