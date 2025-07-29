// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ResourceGatheringTaskWrapper.h"
#include "CoreLogic/City/City.h"
#include "CoreLogic/City/Tasks/SimpleTasks.h"

void UResourceGatheringTaskWrapper::Init(
	UStationaryResourceStorage* InTargetStorage, UResourcePackage* InResourcesRequired, UCity* InCity)
{
	TargetStorage = InTargetStorage;
	PendingResources = InResourcesRequired;
	City = InCity;
}

FTaskStatus UResourceGatheringTaskWrapper::GetTask()
{
	if (!PendingResources->IsEmpty())
	{
		const auto BatchTickets = City->GetCityResources()->TryReserveResourceChunk(PendingResources, TargetStorage->GetTaskTile());
		if (BatchTickets.IsEmpty()) return FTaskStatus::MakeUnaffordable(PendingResources);
		const auto RetrievalTask = NewObject<UResourceGatheringTask>();
		RetrievalTask->Init(TargetStorage, BatchTickets);
		return FTaskStatus::MakeFollowUp(RetrievalTask);
	}
	if (!ResourcesInTransit->IsEmpty())
	{
		return FTaskStatus::MakeWait(10); //TODO Time
	}

	OnTaskDone.Execute();
	return FTaskStatus::MakeResourceGatheringComplete(PendingResources);
}

void UMultiTargetTask::ReorderTargets(const TArray<const ATileGridInterface*>& NewOrder)
{
	RemainingTargets = NewOrder;
	NextTaskStep = ENextTaskStep::FollowRoute;
}

void UResourceGatheringTask::Init(UStationaryResourceStorage* InTargetStorage,
                                  const TArray<UResourceRetrievalTicket*>& InRetrievalTickets)
{
	TargetStorage = InTargetStorage;

	for (const auto Ticket : InRetrievalTickets)
	{
		RetrievalTicketLocations.Add(Ticket->GetTargetTile(), Ticket);
	}
	NextTaskStep = ENextTaskStep::PlanRoute; //TODO Common code?, Super::Init() ?
}

USimpleTask* UResourceGatheringTask::GetNextStep()
{
	switch (NextTaskStep)
	{
	case ENextTaskStep::PlanRoute:
		{
			const auto OrderTargetsTask = NewObject<UOrderTargetsTask>();
			TArray<const ATileGridInterface*> TargetLocations;
			RetrievalTicketLocations.GetKeys(TargetLocations);
			OrderTargetsTask->Init(TargetLocations);
			return OrderTargetsTask;
		}
	case ENextTaskStep::FollowRoute:
		{
			const auto WalkingTask = NewObject<UWalkingTask>();
			if (!RemainingTargets.IsEmpty())
			{
				WalkingTask->Init(RemainingTargets[0]);
				NextTaskStep = ENextTaskStep::PickUpResources;
			} else
			{
				WalkingTask->Init(TargetStorage->GetTaskTile());
				NextTaskStep = ENextTaskStep::DropOffResources;
			}
			return WalkingTask;
		}
	case ENextTaskStep::PickUpResources:
		{
			const auto ResourcePickupTask = NewObject<UResourcePickupTask>();
			const auto RetrievalTicket = RetrievalTicketLocations[RemainingTargets[0]];
			ResourcePickupTask->Init(RetrievalTicket->Source, RetrievalTicket);
			NextTaskStep = ENextTaskStep::FollowRoute;
			return ResourcePickupTask;
		}
	case ENextTaskStep::DropOffResources:
		{
			const auto ResourceDropOffTask = NewObject<UResourceDropOffTask>();
			ResourceDropOffTask->Init(TargetStorage);
			return ResourceDropOffTask;
		}
	default:
		UE_LOG(LogTemp, Warning, TEXT("Invalid TaskState")) //TODO LogError
		return nullptr;
	}
}
