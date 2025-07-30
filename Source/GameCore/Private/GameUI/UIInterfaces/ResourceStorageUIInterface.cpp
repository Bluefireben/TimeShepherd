#include "GameUI/UIInterfaces/ResourceStorageUIInterface.h"

void UResourceStorageUIInterface::Init(AResourceStorageBuilding* ResourceStorageBuilding)
{
}

void UResourceStorageUIInterface::DEBUG_AddResources()
{
	ViewedResourceStorageBuilding->DEBUG_AddResources();
}

void UResourceStorageUIInterface::NotifyResourceAmountChanged()
{
	OnResourceAmountChanged.Broadcast(ViewedResourceStorageBuilding->ViewStoredResources());
}
