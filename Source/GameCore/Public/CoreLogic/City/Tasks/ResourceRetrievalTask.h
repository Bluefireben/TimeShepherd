// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TaskBase.h"
#include "CoreLogic/Resources/ResourceRetrievalTicket.h"
#include "ResourceRetrievalTask.generated.h"

/**
 *
 */
UCLASS()
class GAMECORE_API UResourceRetrievalTask : public UTaskBase
{
	GENERATED_BODY()
public:
	void Init(const ATileGridInterface* InTargetPosition, const TArray<UResourceRetrievalTicket*>& InRetrievalTickets);
	
	UPROPERTY()
	const ATileGridInterface* TargetPosition;
	UPROPERTY()
	TArray<UResourceRetrievalTicket*> RetrievalTickets;
};
