#pragma once
#include "Engine/DataAsset.h"

#include "Resources/ResourceTypes.h"
#include "RecipeData.generated.h"

UENUM()
enum class ERecipeType
{
	Uninitialized
};

UCLASS()
class URecipeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	FString RecipeName;

	UPROPERTY(EditAnywhere)
	FString Description;

	UPROPERTY(EditAnywhere)
	TMap<EResourceType, uint16> ResourcesConsumed;

	UPROPERTY(EditAnywhere)
	TMap<EResourceType, uint16> ResourcesProduced;
};
