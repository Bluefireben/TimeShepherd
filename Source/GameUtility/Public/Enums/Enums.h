#pragma once
#include "Enums.generated.h"

UENUM()
enum class EIncludeExclude
{
	Include,
	Exclude
};

UENUM()
enum ERotationDirection
{
	Clockwise = 1,
	CounterClockwise = -1
};