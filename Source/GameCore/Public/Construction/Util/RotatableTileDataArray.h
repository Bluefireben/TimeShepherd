// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "DataStructures/Matrix.h"
#include "BuildingAssets/TileData.h"
#include "Enums/Enums.h"


/**
 *
 */

struct GAMECORE_API FRotatableTileData
{
	FRotatableTileData() : TileData()
	{
		FacingDirection = TopRight;
	}

	explicit FRotatableTileData(const UTileData* InTileData) : TileData(InTileData)
	{
		FacingDirection = TopRight;
	}

	const UTileData* TileData;
	ERelativePosition FacingDirection;

	void Rotate(const ERotationDirection RotationDirection, const uint16 RotationAmount)
	{
		FacingDirection = StaticCast<ERelativePosition>(FacingDirection +
			StaticCast<uint8>(RotationDirection * RotationAmount / 60) % 6);
	}

	ERelativePosition ApplyRotation(const ERelativePosition RelativePosition) const
	{
		//TODO Buildings can have unique rotation rules, careful?
		return StaticCast<ERelativePosition>((RelativePosition + FacingDirection) % 6);
	}
};

//DEPRECATED, AVOID USE IF POSSIBLE
struct GAMECORE_API FRotatableTileDataArray
{
private:
	TArray<FRotatableTileData> TileDataArray;

public:
	FRotatableTileDataArray()
	{
	}

	explicit FRotatableTileDataArray(const TArray<UTileData*>& InTileDataArray)
	{
		for (const auto TileData : InTileDataArray) {
			TileDataArray.Add(FRotatableTileData(TileData));
		}
	}

	TArray<FRotatableTileData> GetArray()
	{
		return TileDataArray;
	}

	///
	/// @param RotationDirection Either 1 or -1
	/// @param RotationAmount Amount of degrees to rotate, must be multiple of 60
	void Rotate(const ERotationDirection RotationDirection, const uint16 RotationAmount)
	{
		for (auto RotatableTileData : TileDataArray)
		{
			RotatableTileData.Rotate(RotationDirection, RotationAmount);
		}
	}

	int Num() const
	{
		return TileDataArray.Num();
	}

	FRotatableTileData& operator[](const int Index) { return TileDataArray[Index]; }
	const FRotatableTileData& operator[](const int Index) const { return TileDataArray[Index]; }

	TArray<FRotatableTileData>::RangedForIteratorType begin()
	{
		return TileDataArray.begin();
	}

	TArray<FRotatableTileData>::RangedForIteratorType end()
	{
		return TileDataArray.end();
	}

	TArray<FRotatableTileData>::RangedForConstIteratorType begin() const
	{
		return TileDataArray.begin();
	}

	TArray<FRotatableTileData>::RangedForConstIteratorType end() const
	{
		return TileDataArray.end();
	}
};
