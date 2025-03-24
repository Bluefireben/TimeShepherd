#include "Construction/Buildings/WorkBuilding.h"
#include "CoreLogic/Villagers/Villager.h"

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
	CurrentEfficiency = VillagerMultiplier * SpeedOfTime;
}


TMap<EResourceType, int32> AWorkBuilding::GetResourceTurnover() const
{
	//TODO Implement
	return {};
}

void AWorkBuilding::ReserveProduction(const TMap<AWorkBuilding*, TTuple<EResourceType, float>>& ReservedProduction)
{
	ResourceDistributionHandler.CalibrateDistribution(ReservedProduction);
}


UWorkBuildingInfo::UWorkBuildingInfo()
{
}
