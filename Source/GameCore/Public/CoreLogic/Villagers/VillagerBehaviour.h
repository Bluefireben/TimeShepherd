// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Tile.h"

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

	FORCEINLINE void SetPath(const TArray<ATile*> Path) { CurrentPath = Path; }

private:
	TArray<TObjectPtr<ATile>> CurrentPath;

	EDirection LastDirection;
	TObjectPtr<ATile> CurrentTile;
	FVector NextPathNodePosition;
	float CurrentSpeed;

	void MoveStep();
	void SetNextNodePosition();
};
