#include "Construction/Buildings/WorkBuilding.h"
#include "CoreLogic/Villagers/Villager.h"
#include "Construction/TileSystem/InputTile.h"
#include "Construction/TileSystem/OutputTile.h"

AWorkBuilding::AWorkBuilding()
{
	CurrentEfficiency = 1;
	Priority = 1;
}

bool AWorkBuilding::Enter(AVillager* Villager)
{
	if (ABuilding::Enter(Villager))
	{
		RecalculateEfficiency();
		return true;
	}
	return false;
}

void AWorkBuilding::Exit(AVillager* Villager)
{
	ABuilding::Exit(Villager);
	RecalculateEfficiency();
}

void AWorkBuilding::Tick(const float DeltaSeconds)
{
	ABuilding::Tick(DeltaSeconds);

	if (CurrentTask)
	{
		CurrentTask->Tick();
	}
}

void AWorkBuilding::SelectTask(FVillagerTask* Task)
{
	CurrentTask = Task;
}

void AWorkBuilding::RecalculateEfficiency()
{
	const float VillagerMultiplier = TotalVillagerSpace == 0 ? 1 : Villagers.Num() / TotalVillagerSpace;
	//CurrentEfficiency = VillagerMultiplier * SpeedOfTime;
}


TMap<EResourceType, int32> AWorkBuilding::GetResourceThroughput() const
{
	//TODO Implement
	return {};
}

void AWorkBuilding::ReserveProduction(const TMap<AWorkBuilding*, TTuple<EResourceType, float>>& ReservedProduction)
{
	ResourceDistributionHandler.CalibrateDistribution(ReservedProduction);
}

void AWorkBuilding::RegisterInputTile(AInputTile* InInputTile, const float MaximumWeight)
{
	InputTile = InInputTile;
	InputStorage = NewObject<UStationaryResourceStorage>();
	InputStorage->Init({}, MaximumWeight, InputTile);
	InputTile->SetupStorageLink(InputStorage);
}

void AWorkBuilding::RegisterOutputTile(AOutputTile* InInputTile, const float MaximumWeight)
{
	//TODO
}

void AWorkBuilding::SelectRecipe(const URecipeData* NewRecipe)
{
	for (const auto [ResourceType, Amount] : NewRecipe->ResourcesConsumed)
	{
		ResourceThroughput[ResourceType] += Amount;
	} //TODO Recipe logic
	OnThroughputChange.Execute(ResourceThroughput);
}

void AWorkBuilding::DeselectRecipe(const URecipeData* RemovedRecipe)
{
	for (const auto [ResourceType, Amount] : RemovedRecipe->ResourcesConsumed)
	{
		ResourceThroughput[ResourceType] -= Amount;
	}
	//TODO Recipe logic
	//TODO Return stored resources to warehouse via city if not required for any recipe
	OnThroughputChange.Execute(ResourceThroughput);
}

UWorkBuildingInfo::UWorkBuildingInfo()
{
}
