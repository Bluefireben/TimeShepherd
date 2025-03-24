// Fill out your copyright notice in the Description page of Project Settings.

#include "HousingDataFactory.h"
#include "BuildingAssets/HousingData.h"

UHousingDataFactory::UHousingDataFactory()
{
	SupportedClass = UHousingData::StaticClass();
	bCreateNew = true;
}

UObject* UHousingDataFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, const FName InName, const EObjectFlags Flags,
                                               UObject* Context,
                                               FFeedbackContext* Warn)
{
	return NewObject<UHousingData>(InParent, InClass, InName, Flags, Context);
}
