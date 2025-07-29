#include "Construction/Buildings/ResourceStorage.h"

AResourceStorageBuilding::AResourceStorageBuilding()
{
	ResourceStorageComponent = CreateDefaultSubobject<UResourceStorageComponent>("ResourceStorageComponent");
}

void AResourceStorageBuilding::Init(const uint32 MaxWeight)
{
	ResourceStorageComponent->Init(Tiles.EntryTile, {{EResourceStorageType::AnyAccess, MaxWeight}}, City);
}

UUIData* AResourceStorageBuilding::GetInfo() const
{
	auto BuildingUIData = Super::GetInfo();
	BuildingUIData->BindFunctions(this, {{EUIFunctionType::DebugAction, &AResourceStorageBuilding::DEBUG_AddResources}});
	return BuildingUIData;
}
