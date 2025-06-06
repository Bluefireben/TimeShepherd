#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "CoreLogic/Resources/ResourceStorages.h"

void UResourceRetrievalTicket::Init(const ATileGridInterface* InStoragePosition, UStationaryResourceStorage* InSource)
{
	StoragePosition = InStoragePosition;
	Source = InSource;
}

void UResourceRetrievalTicket::Fill(UResourcePackage* Package)
{
	StoredResources = Package;
}

void UResourceRetrievalTicket::Retrieve(UResourceStorage* ContainerToFillInto)
{
	//Source->Retrieve(ContainerToFillInto.Transfer(StoredResources)); TODO
}

void UResourceRetrievalTicket::ReleaseResources()
{
	Source->ReleaseResources(this);
	StoredResources->Empty(); //TODO Default when this is destroyed?
}

void UResourceRetrievalTicket::DeleteResources()
{
	Source->Retrieve(this);
	StoredResources->Empty(); //TODO Default when this is destroyed?
}

const ATileGridInterface* UResourceRetrievalTicket::GetTargetTile() const
{
	return StoragePosition;
}
