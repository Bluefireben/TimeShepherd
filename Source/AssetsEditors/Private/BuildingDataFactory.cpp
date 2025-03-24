// Fill out your copyright notice in the Description page of Project Settings.

#include "BuildingDataFactory.h"
#include "BuildingAssets/BuildingData.h"

UBuildingDataFactory::UBuildingDataFactory()
{
	SupportedClass = UBuildingData::StaticClass();
	bCreateNew = true;
}

UObject* UBuildingDataFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, const FName InName, const EObjectFlags Flags, UObject* Context,
                                                FFeedbackContext* Warn)
{
	return NewObject<UBuildingData>(InParent, InClass, InName, Flags, Context);
}