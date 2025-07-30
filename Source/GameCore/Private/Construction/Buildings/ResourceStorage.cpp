#include "Construction/Buildings/ResourceStorage.h"

#include "GameUI/UIInterfaces/ResourceStorageUIInterface.h"

AResourceStorageBuilding::AResourceStorageBuilding()
{
	ResourceStorageComponent = CreateDefaultSubobject<UResourceStorageComponent>("ResourceStorageComponent");
}

void AResourceStorageBuilding::Init(const uint32 MaxWeight)
{
	ResourceStorageComponent->Init(Tiles.EntryTile, {{EResourceStorageType::AnyAccess, MaxWeight}}, City);
}

UUIData* AResourceStorageBuilding::GetInterface()
{
	const auto Interface = NewObject<UResourceStorageUIInterface>(this);
	Interface->Init(this);
	return Interface;
}

const UResourceAmount* AResourceStorageBuilding::ViewStoredResources()
{
	return ResourceStorageComponent->Storages[EResourceStorageType::AnyAccess];
}

void AResourceStorageBuilding::DEBUG_AddResources()
{
	
}
