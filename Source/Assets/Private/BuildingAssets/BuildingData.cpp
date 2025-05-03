// Fill out your copyright notice in the Description page of Project Settings.

#include "BuildingAssets/BuildingData.h"

UBuildingData::UBuildingData(): PreviewMesh(nullptr), FinalMesh(nullptr)
{
	ConstructableType = EConstructableType::Uninitialized;
	Cost = FResourcePackage();
	Name = "";
	ToolTip = "";
}
