#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "CoreLogic/Resources/ResourceStorages.h"

void UResourceRetrievalTicket::Init(const ATileGridInterface* InStoragePosition, UStationaryResourceStorage* InSource)
{
	StoragePosition = InStoragePosition;
	Source = InSource;
}

void UResourceRetrievalTicket::ReleaseResources()
{
	Source->ReleaseResources(this);
}

void UResourceRetrievalTicket::DeleteResources()
{
	Source->Retrieve(this);
}

const ATileGridInterface* UResourceRetrievalTicket::GetTargetTile() const
{
	return StoragePosition;
}
