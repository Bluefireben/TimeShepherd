#include "Construction/Util/ConstructionUtility.h"
#include "CommonUtil/CustomLogs.h"

TTuple<ERoadType, int16, bool> FConstructionUtility::GetRoadTypeAndRotation(const uint8 NeighborConnectionsMap, int16 CurrentRotation)
{
	constexpr uint16 FacingTopRight = 30;
	constexpr uint16 FacingRight = 90;
	constexpr uint16 FacingBottomRight = 150;
	constexpr uint16 FacingBottomLeft = 210;
	constexpr uint16 FacingLeft = 270;
	constexpr uint16 FacingTopLeft = 330;

	switch (NeighborConnectionsMap)
	{
	case 0: //Nothing -> Keep previous configuration OR revert to straight/other default?
		return {ERoadType::Detached, CurrentRotation, false};
	case 1: //TopRight
		return {ERoadType::DeadEnd, FacingTopRight, false};
	case 2: //Right
		return {ERoadType::DeadEnd, FacingRight, false};
	case 3: //TopRight-Right
		return {ERoadType::AdjacentCurve, FacingTopRight, false};
	case 4: //BottomRight
		return {ERoadType::DeadEnd, FacingBottomRight, false};
	case 5: //TopRight-BottomRight
		return {ERoadType::SplitCurve, FacingTopRight, false};
	case 6: //Right-BottomRight
		return {ERoadType::AdjacentCurve, FacingRight, false};
	case 7: //TopRight-Right-BottomRight
		return {ERoadType::AdjacentThreeWay, FacingTopRight, false};
	case 8: //BottomLeft
		return {ERoadType::DeadEnd, FacingBottomLeft, false};
	case 9: //TopRight-BottomLeft
		return {ERoadType::Straight, FacingTopRight, false};
	case 10: //Right-BottomLeft
		return {ERoadType::SplitCurve, FacingRight, false};
	case 11: //TopRight-Right-BottomLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 12: //BottomRight-BottomLeft
		return {ERoadType::AdjacentCurve, FacingBottomRight, false};
	case 13: //TopRight-BottomRight-BottomLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 14: //Right-BottomRight-BottomLeft
		return {ERoadType::AdjacentThreeWay, FacingRight, false};
	case 15: //TopRight-Right-BottomRight-BottomLeft
		return {ERoadType::AdjacentFourWay, FacingTopRight, false};
	case 16: //Left
		return {ERoadType::DeadEnd, FacingLeft, false};
	case 17: //TopRight-Left
		return {ERoadType::SplitCurve, FacingLeft, false};
	case 18: //Right-Left
		return {ERoadType::Straight, FacingRight, false};
	case 19: //TopRight-Right-Left
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 20: //BottomRight-Left
		return {ERoadType::SplitCurve, FacingBottomRight, false};
	case 21: //TopRight-BottomRight-Left
		return {ERoadType::AllSplitThreeWay, FacingTopRight, false};
	case 22: //Right-BottomRight-Left
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 23: //TopRight-Right-BottomRight-Left
		return {ERoadType::SingleSplitFourWay, FacingTopRight, false};
	case 24: //BottomLeft-Left
		return {ERoadType::AdjacentCurve, FacingBottomLeft, false};
	case 25: //TopRight-BottomLeft-Left
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 26: //Right-BottomLeft-Left
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 27: //TopRight-Right-BottomLeft-Left
		return {ERoadType::PairSplitFourWay, 0, false}; //TODO
	case 28: //BottomRight-BottomLeft-Left
		return {ERoadType::AdjacentThreeWay, FacingBottomRight, false};
	case 29: //TopRight-BottomRight-BottomLeft-Left
		return {ERoadType::SingleSplitFourWay, FacingBottomRight, false};
	case 30: //Right-BottomRight-BottomLeft-Left
		return {ERoadType::AdjacentFourWay, FacingRight, false};
	case 31: //TopRight-Right-BottomRight-BottomLeft-Left
		return {ERoadType::FiveWaySection, FacingTopRight, false};
	case 32: //TopLeft
		return {ERoadType::DeadEnd, FacingTopLeft, false};
	case 33: //TopRight-TopLeft
		return {ERoadType::AdjacentCurve, FacingTopLeft, false};
	case 34: //Right-TopLeft
		return {ERoadType::SplitCurve, FacingTopLeft, false};
	case 35: //TopRight-Right-TopLeft
		return {ERoadType::AdjacentThreeWay, FacingTopLeft, false};
	case 36: //BottomRight-TopLeft
		return {ERoadType::Straight, FacingBottomRight, false};
	case 37: //TopRight-BottomRight-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 38: //Right-BottomRight-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 39: //TopRight-Right-BottomRight-TopLeft
		return {ERoadType::AdjacentFourWay, FacingTopLeft, false};
	case 40: //BottomLeft-TopLeft
		return {ERoadType::SplitCurve, FacingBottomLeft, false};
	case 41: //TopRight-BottomLeft-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 42: //Right-BottomLeft-TopLeft
		return {ERoadType::AllSplitThreeWay, FacingRight, false};
	case 43: //TopRight-Right-BottomLeft-TopLeft
		return {ERoadType::SingleSplitFourWay, FacingTopLeft, false};
	case 44: //BottomRight-BottomLeft-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 45: //TopRight-BottomRight-BottomLeft-TopLeft
		return {ERoadType::PairSplitFourWay, 0, false}; //TODO
	case 46: //Right-BottomRight-BottomLeft-TopLeft
		return {ERoadType::SingleSplitFourWay, FacingRight, false};
	case 47: //TopRight-Right-BottomRight-BottomLeft-TopLeft
		return {ERoadType::FiveWaySection, FacingTopLeft, false};
	case 48: //Left-TopLeft
		return {ERoadType::AdjacentCurve, FacingLeft, false};
	case 49: //TopRight-Left-TopLeft
		return {ERoadType::AdjacentThreeWay, FacingLeft, false};
	case 50: //Right-Left-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 51: //TopRight-Right-Left-TopLeft
		return {ERoadType::AdjacentFourWay, FacingLeft, false};
	case 52: //BottomRight-Left-TopLeft
		return {ERoadType::SingleSplitThreeWay, 0, false}; //TODO
	case 53: //TopRight-Left-TopLeft
		return {ERoadType::AdjacentThreeWay, FacingLeft, false};
	case 54: //Right-BottomRight-Left-TopLeft
		return {ERoadType::PairSplitFourWay, 0, false}; //TODO
	case 55: //TopRight-Right-BottomRight-Left-TopLeft
		return {ERoadType::FiveWaySection, FacingLeft, false};
	case 56: //BottomLeft-Left-TopLeft
		return {ERoadType::AdjacentThreeWay, FacingBottomLeft, false};
	case 57: //TopRight-BottomLeft-Left-TopLeft
		return {ERoadType::AdjacentFourWay, FacingBottomLeft, false};
	case 58: //Right-BottomLeft-Left-TopLeft
		return {ERoadType::SingleSplitFourWay, FacingBottomLeft, false};
	case 59: //TopRight-Right-BottomLeft-Left-TopLeft
		return {ERoadType::FiveWaySection, FacingBottomLeft, false};
	case 60: //BottomRight-BottomLeft-Left-TopLeft
		return {ERoadType::AdjacentFourWay, FacingBottomRight, false};
	case 61: //TopRight-BottomRight-BottomLeft-Left-TopLeft
		return {ERoadType::FiveWaySection, FacingBottomRight, false};
	case 62: //Right-BottomRight-BottomLeft-Left-TopLeft
		return {ERoadType::FiveWaySection, FacingRight, false};
	case 63: //All
		return {ERoadType::SixWaySection, CurrentRotation, false};
	default: LOG(LogCycleConstruction, Warning, "Invalid Value stored in NeighborConnectionsMap");
		return {ERoadType::Straight, 0, false};
	}
}

uint8 FConstructionUtility::GetRotationStep(const EConstructableType ConstructableType)
{
	switch (ConstructableType)
	{
	case EConstructableType::Uninitialized:
		checkf(false, TEXT("Invalid ConstructableType passed to GetRotationStep: Uninitialized"))
	case EConstructableType::Road:
		return 0; //TODO What to do here? Rotate Mesh maybe?
	case EConstructableType::GoldMine:
		return 120;
	case EConstructableType::RowHouse:
		return 180;
	case EConstructableType::NotImplementedYet:
		return 0;
	}
	return 0;
}
