#include "Construction/Buildings/ConstructionSite.h"

#include "Construction/Buildings/BuildingFactory.h"
#include "Construction/TileSystem/BuildingTile.h"
#include "BuildingAssets/BuildingData.h"
#include "GridHex.h"
#include "GameUI/UIInterfaces/ConstructionSiteUIInterface.h"

AConstructionSite::AConstructionSite()
{
}

void AConstructionSite::Init(UBuildingData* InBuildingData, const ERelativePosition InFacingDirection)
{
	SelectionComponent->Init(InBuildingData->ConstructionSiteMesh);
	BuildingData = InBuildingData;
	FacingDirection = InFacingDirection;

	//TODO Register Construction Task
}

UUIData* AConstructionSite::GetInfo() const
{
	const auto ConstructionSiteUIInterface = NewObject<UConstructionSiteUIInterface>();
	ConstructionSiteUIInterface->Init(this);
	return ConstructionSiteUIInterface;
}

void AConstructionSite::Destroy()
{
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

void AConstructionSite::PlaceBuilding()
{
	for (const auto Hex : Hexes)
	{
		Hex->RemoveTile(); //Cleanup own tiles
	}
	GetWorld()->GetSubsystem<UBuildingFactory>()->PlaceBuilding(BuildingData, Hexes,Hexes[0]->GetNodeWorldPosition
		(BuildingData->CenterPositionType), City, FacingDirection);

	Destroy();
}
