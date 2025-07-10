// Fill out your copyright notice in the Description page of Project Settings.


#include "CoreLogic/City/Tasks/ResourceRetrievalTask.h"

void UResourceRetrievalTask::Init(
	const ATileGridInterface* InTargetPosition, const TArray<UResourceRetrievalTicket*>& InRetrievalTickets)
{
	TargetPosition = InTargetPosition;
	RetrievalTickets = InRetrievalTickets;
}
