#include "Construction/Buildings/BuildingWithInput.h"

#include "Construction/TileSystem/InputTile.h"

IBuildingWithInput::IBuildingWithInput()
{
	InputTile = nullptr;
	InputStorage = FStationaryResourceStorage();
}

void IBuildingWithInput::RegisterInputTile(AInputTile* InInputTile, const float MaximumWeight)
{
	InputTile = InInputTile;
	InputStorage = FStationaryResourceStorage({}, MaximumWeight, InputTile);
	InputTile->SetupStorageLink(&InputStorage);
}

void IBuildingWithInput::AddRecipe(const URecipeData* NewRecipe)
{
	bool RequiredResourcesChanged = false;
	for (const auto [ResourceType, Amount] : NewRecipe->ResourcesConsumed) //TODO Convert to only key iteration
	{
		RequiredResourcesChanged |= ResourceTypesNeededByRecipes[ResourceType]++ == 0;
	}
	if (RequiredResourcesChanged) UpdateAllowedResources();
}

void IBuildingWithInput::RemoveRecipe(const URecipeData* RemovedRecipe)
{
	bool RequiredResourcesChanged = false;
	for (const auto [ResourceType, Amount] : RemovedRecipe->ResourcesConsumed)
	{
		RequiredResourcesChanged |= --ResourceTypesNeededByRecipes[ResourceType] == 0; //TODO Checking for 0? (negative)
	}
	if (RequiredResourcesChanged) UpdateAllowedResources();
}

void IBuildingWithInput::UpdateAllowedResources()
{
	TArray<EResourceType> AllowedResourceTypes;
	for (auto [ResourceType, RequiringRecipes] : ResourceTypesNeededByRecipes)
	{
		if (RequiringRecipes != 0)
		{
			AllowedResourceTypes.Add(ResourceType);
		}
	}
	InputStorage.SetAllowedResources(AllowedResourceTypes);
	//TODO Return stored resources to warehouse via city
}
