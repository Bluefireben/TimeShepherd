// Fill out your copyright notice in the Description page of Project Settings.

#include "GameUI/UIInterfaces/ConstructionSiteUIInterface.h"
#include "Construction/Buildings/ConstructionSite.h"

void UConstructionSiteUIInterface::Init(const AConstructionSite* InViewedConstructionSite)
{
	Name = "Construction Site";
	Description = "TODO";
}

void UConstructionSiteUIInterface::FinishBuildingDEBUG() const
{
	ViewedConstructionSite->PlaceBuilding();
}

void UConstructionSiteUIInterface::DestroyObject() const
{
	ViewedConstructionSite->Destroy();
}
