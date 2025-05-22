#pragma once
#include "Misc/EnumRange.h"
#include "PositionalEnums.generated.h"

UENUM()
enum class EPosition
{
	Top,
	Right,
	Bottom,
	Left
};

UENUM()
enum ERelativePosition : uint8
{
	TopRight,
	Right,
	BottomRight,
	BottomLeft,
	Left,
	TopLeft
};

ENUM_RANGE_BY_VALUES(ERelativePosition, TopRight, Right, BottomRight, BottomLeft, Left, TopLeft)

//TODO Wrap in class
static ERelativePosition InvertPosition(const ERelativePosition Position)
{
	return StaticCast<ERelativePosition>((Position + 3) % 6);
}

inline ERelativePosition operator+(const ERelativePosition PositionA, const ERelativePosition PositionB)
{
	return StaticCast<ERelativePosition>((StaticCast<int>(PositionA) + StaticCast<int>(PositionB)) % 6);
}

inline TArray<ERelativePosition> operator*(const ERelativePosition Position, const int Factor)
{
	TArray<ERelativePosition> Result;
	for (int i = 0; i < Factor; i++)
	{
		Result.Add(Position);
	}
	return Result;
}

inline TArray<ERelativePosition> operator+(const TArray<ERelativePosition>& ArrayA, const TArray<ERelativePosition>& ArrayB) {
	TArray<ERelativePosition> Result;
	Result.Append(ArrayA);
	Result.Append(ArrayB);
	return Result;
}
