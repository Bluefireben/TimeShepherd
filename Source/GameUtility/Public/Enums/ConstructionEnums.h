#pragma once
#include "CoreMinimal.h"

#include "PositionalEnums.h"
#include "ConstructionEnums.generated.h"

UENUM()
enum class ETerrainType : uint8
{
	Grass, //Default
	Mountain,
	NotImplementedYet //Has to be last element for iteration
};

ENUM_RANGE_BY_COUNT(ETerrainType, ETerrainType::NotImplementedYet)

UENUM(BlueprintType, Blueprintable)
enum class EConstructableType : uint8
{
	Uninitialized,

	Road,
	//Producers
	GoldMine,

	//Consumers

	//Housing
	RowHouse,

	NotImplementedYet
};

UENUM()
enum class ETileType : uint8
{
	Uninitialized,
	Road,
	Entry,
	Input,
	Output,
	Wall,
	NotImplementedYet
};

UENUM()
enum class ERoadType : uint8
{
	NoConnection, //TODO Name
	DeadEnd, //Default: TopRight
	Straight, //Default: TopRight-BottomLeft
	AdjacentCurve, //Default: TopRight-Right
	SplitCurve, //Default: TopRight-BottomRight
	AdjacentThreeWay, //Default: TopRight-Right-BottomRight
	SingleSplitThreeWay, //Default: TopRight-Right-BottomLeft
	AllSplitThreeWay, //Default: TopRight-BottomRight-Left
	AdjacentFourWay, //Default: TopRight-Right-BottomRight-BottomLeft
	SingleSplitFourWay, //Default: TopRight-Right-BottomRight-Left
	PairSplitFourWay, //Default: TopRight-Right-BottomLeft-Left
	FiveWaySection, //Default: All except TopLeft
	SixWaySection //Only one option
};

UENUM()
enum class EPositionInHex : uint8
{
	Center,
	NorthCorner,
	NorthEastEdge,
	NorthEastCorner,
	EastEdge,
	SouthEastCorner,
	SouthEastEdge,
	SouthCorner,
	SouthWestEdge,
	SouthWestCorner,
	WestEdge,
	NorthWestCorner,
	NorthWestEdge,
	Uninitialized UMETA(Hidden)
};

ENUM_RANGE_BY_COUNT(EPositionInHex, EPositionInHex::Uninitialized)
