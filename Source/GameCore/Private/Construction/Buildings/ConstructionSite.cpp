#include "Construction/Buildings/ConstructionSite.h"

#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "BuildingAssets/BuildingData.h"
#include "GridHex.h"
#include "CoreLogic/City/City.h"
#include "CoreLogic/City/Tasks/ConstructionTaskWrapper.h"
#include "CoreLogic/City/Tasks/TaskWrapper.h"
#include "GameUI/UIInterfaces/ConstructionSiteUIInterface.h"

AConstructionSite::AConstructionSite()
{
	ResourceStorageComponent = CreateDefaultSubobject<UResourceStorageComponent>("ResourceStorageComponent");
}

void AConstructionSite::Init(UBuildingData* InBuildingData, const ERelativePosition InFacingDirection)
{
	SelectionComponent->Init(InBuildingData->ConstructionSiteMesh);
	BuildingData = InBuildingData;
	FacingDirection = InFacingDirection;
	ConstructionTicksRemaining = BuildingData->WorkTicksRequired;
	//TODO Number of workers on constr site, config file with constants?
	ConstructionTask = UTaskWrapper::MakeTask<UConstructionTaskWrapper>(this, this, BuildingData->Cost, 4, City);
	City->AddTask(ConstructionTask);

	ResourceStorageComponent->Init(Tiles.EntryTile, {{EResourceStorageType::Input, 10}}, City); //TODO InputWeight
}

UUIData* AConstructionSite::GetInterface()
{
	const auto ConstructionSiteUIInterface = NewObject<UConstructionSiteUIInterface>(); //TODO Common code, template it?
	ConstructionSiteUIInterface->Init(this);
	return ConstructionSiteUIInterface;
}

void AConstructionSite::Destroy()
{
	City->CancelTask(ConstructionTask);
	AActor::Destroy();
}

void AConstructionSite::Destroyed()
{
	//TODO IMplement
}

void AConstructionSite::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

ATileGridInterface* AConstructionSite::GetTaskTile() const
{
	return Tiles.EntryTile; //TODO Entry
}

UStationaryResourceStorage* AConstructionSite::GetResourceStorage() const
{
	return ResourceStorageComponent->Storages[EResourceStorageType::Input];
}

void AConstructionSite::PlaceBuilding()
{
	for (const auto Hex : Hexes)
	{
		Hex->RemoveTile(); //Cleanup own tiles
	}
	const auto BuildingParams = FBuildingParams(
		Hexes,
		Tiles,
		GetActorLocation(),
		FacingDirection,
		City
	);
	GetWorld()->GetSubsystem<UBuildingFactory>()->PlaceBuilding(BuildingData, BuildingParams);

	Destroy();
}
