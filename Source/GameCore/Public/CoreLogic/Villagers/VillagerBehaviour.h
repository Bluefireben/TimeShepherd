// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "TileGridInterface.h"

//TODO Move into common utility
enum class EDirection
{
	Horizontal,
	Vertical
};

class FVillagerBehaviour
{
public:
	FVillagerBehaviour();

	FORCEINLINE void SetPath(const TArray<ATileGridInterface*> Path) { CurrentPath = Path; }

private:
	TArray<TObjectPtr<ATileGridInterface>> CurrentPath;

	EDirection LastDirection;
	TObjectPtr<ATileGridInterface> CurrentTile;
	FVector NextPathNodePosition;
	float CurrentSpeed;

	void MoveStep();
	void SetNextNodePosition();
};
