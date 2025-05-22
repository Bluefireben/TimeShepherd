#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "CoreLogic/Resources/ResourceStorages.h"

FResourceRetrievalTicket::FResourceRetrievalTicket(const ATileGridInterface* InStoragePosition, FResourcePackage InRetrievableAmount,
									                 FStationaryResourceStorage* InSource) : RemainingAmount(InRetrievableAmount)
{
	//TODO ! Not CopyAssignable anymore due to reference property !
	//TODO Check what happens here? Local copy -> Reference (RetrievableAmount)
	StoragePosition = InStoragePosition;
	Source = InSource;
}

void FResourceRetrievalTicket::Retrieve(FResourceStorage& ContainerToFillInto) const
{
	Source->Retrieve(ContainerToFillInto.Transfer(RemainingAmount));
}

void FResourceRetrievalTicket::ReleaseResources() const
{
	Source->ReleaseResources(RemainingAmount);
	RemainingAmount.Empty();
}

void FResourceRetrievalTicket::DeleteResources() const
{
	Source->Retrieve(RemainingAmount);
	RemainingAmount.Empty();
}

const ATileGridInterface* FResourceRetrievalTicket::GetTargetTile() const
{
	return StoragePosition;
}
