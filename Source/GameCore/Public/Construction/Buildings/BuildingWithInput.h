#pragma once
#include "CoreLogic/Resources/ResourceStorages.h"
#include "RecipeAssets/RecipeData.h"

class AInputTile;

class IBuildingWithInput
{
public:
	IBuildingWithInput();

protected:
	void RegisterInputTile(AInputTile* InInputTile, const float MaximumWeight);
	//So far only 1 Input Tile possible, expand to TArray<> for multiples
	//TODO Think of a way to avoid having to write a foreach to register tiles in each subclass
	void AddRecipe(const URecipeData* NewRecipe);
	void RemoveRecipe(const URecipeData* RemovedRecipe);

private:
	void UpdateAllowedResources();

	TMap<EResourceType, int> ResourceTypesNeededByRecipes; //ResourceType -> Amount of Recipes requiring that Type

	AInputTile* InputTile;
	FStationaryResourceStorage InputStorage;
};
