#include "CoreLogic/Resources/ResourceStorageComponent.h"
#include "CoreLogic/City/City.h"

void UResourceStorageComponent::Init(const ATileGridInterface* AccessPoint,
                                     const std::initializer_list<TPair<EResourceStorageType, uint32>>& InStorages, UCity* City)
{
	for (const auto [StorageType, MaxWeight] : InStorages)
	{
		const auto Storage = NewObject<UStationaryResourceStorage>(this);
		Storage->Init(MaxWeight, AccessPoint);
		Storages.Add(StorageType, Storage);
	}
	//TODO Register storages to city?
}
