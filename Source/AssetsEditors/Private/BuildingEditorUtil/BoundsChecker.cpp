#include "BuildingEditorUtil/BoundsChecker.h"

using namespace HexGeometry;

constexpr FCustomVector2D::FCustomVector2D(const FVector2D& Other)
{
	X = Other.X;
	Y = Other.Y;
}

FCustomVector2D FCustomVector2D::operator+(const FCustomVector2D& Other) const
{
	return FCustomVector2D(X + Other.X, Y + Other.Y);
}

FVector2D FCustomVector2D::operator+(const FVector2D& Other) const
{
	return FVector2D(X + Other.X, Y + Other.Y);
}

FCustomVector2D& FCustomVector2D::operator=(const FCustomVector2D& Other)
{
	X = Other.X;
	Y = Other.Y;
	return *this;
}

FCustomVector2D& FCustomVector2D::operator=(const FVector2D& Other)
{
	X = Other.X;
	Y = Other.Y;
	return *this;
}

bool FCustomVector2D::operator==(const FCustomVector2D& Other) const
{
	return X == Other.X && Y == Other.Y;
}

FVector2D HexGeometry::operator+(const FVector2D& NormalVec2D, const FCustomVector2D& CustomVec2D)
{
	return CustomVec2D + NormalVec2D;
}

FCustomVector2D HexGeometry::operator*(const float Factor, const FCustomVector2D& CustomVec2D)
{
	return FCustomVector2D(CustomVec2D.X * Factor, CustomVec2D.Y * Factor);
};

TArray<FVector2D> HexGeometry::GetTilePositions(UTileData* CenterTileData, const FVector2D& CenterPosition)
{
	TArray<FVector2D> TilePositions;
	TArray<UTileData*> VisitedTileData;
	GetTilePositionsRec(TilePositions, CenterTileData, CenterPosition, VisitedTileData);
	return TilePositions;
}

void HexGeometry::GetTilePositionsRec(TArray<FVector2D>& OutTilePositions, UTileData* CurTileData, const FVector2D& CurPosition, TArray<UTileData*>& VisitedTileData)
{
	OutTilePositions.Add(CurPosition);
	VisitedTileData.Add(CurTileData);

	for (uint8 NeighborPos = 0; NeighborPos < 6; NeighborPos++)
	{
		const auto Neighbor = CurTileData->Neighbors[NeighborPos];
		if (!Neighbor || VisitedTileData.Contains(Neighbor)) continue;
		GetTilePositionsRec(OutTilePositions, Neighbor, CurPosition + GetNeighborVector(NeighborPos), VisitedTileData);
	}
}

void FBoundsChecker::Calibrate(const uint8 InRadius, const ESelectionGeometry InSelectionGeometry)
{
	Radius = InRadius;
	SelectionGeometry = InSelectionGeometry;

	switch (InSelectionGeometry)
	{
	case ESelectionGeometry::Hexagon:
		SetHexagonVertices();
		break;
	case ESelectionGeometry::Triangle:
		SetTriangleVertices();
		break;
	case ESelectionGeometry::ReverseTriangle:
		SetReverseTriangleVertices();
		break;
	case ESelectionGeometry::VerticalDiamond:
		SetVerticalDiamondVertices();
		break;
	case ESelectionGeometry::RightDiagonalDiamond:
		SetRightDiagonalDiamondVertices();
		break;
	case ESelectionGeometry::LeftDiagonalDiamond:
		SetLeftDiagonalDiamondVertices();
		break;
	}
}

bool FBoundsChecker::CheckPosition(const FVector2D& Position)
{
	const FCustomVector2D PositionAsCustomVector = Position;
	switch (SelectionGeometry)
	{
	case ESelectionGeometry::Hexagon:
		return CheckWithinHexagon(PositionAsCustomVector);
	case ESelectionGeometry::Triangle:
		return CheckWithinTriangle(PositionAsCustomVector);
	case ESelectionGeometry::ReverseTriangle:
		return CheckWithinReverseTriangle(PositionAsCustomVector);
	case ESelectionGeometry::VerticalDiamond:
		return CheckWithinVerticalDiamond(PositionAsCustomVector);
	case ESelectionGeometry::RightDiagonalDiamond:
		return CheckWithinRightDiagonalDiamond(PositionAsCustomVector);
	case ESelectionGeometry::LeftDiagonalDiamond:
		return CheckWithinLeftDiagonalDiamond(PositionAsCustomVector);
	}
	return false; //TODO Error
}

void FBoundsChecker::SetHexagonVertices()
{
	if (Radius == 1) return; //Only need to check later whether pos == (0,0)

	VertexA = (Radius - 1) * UpRightVector;
	VertexB = (Radius - 1) * RightVector;
	VertexC = (Radius - 1) * DownRightVector;
	VertexD = (Radius - 1) * DownLeftVector;
	VertexE = (Radius - 1) * LeftVector;
	VertexF = (Radius - 1) * UpLeftVector;
}

void FBoundsChecker::SetTriangleVertices()
{
	static constexpr FCustomVector2D HexPosAboveCenter = FCustomVector2D(0, 0.5);
	static constexpr FCustomVector2D HexPosBotRightOfCenter = FCustomVector2D(0.5, -0.25);
	static constexpr FCustomVector2D HexPosBotLeftOfCenter = FCustomVector2D(-0.5, -0.25);
	if (Radius == 1)
	{
		//Special Case, just a triangle
		VertexA = HexPosAboveCenter;
		VertexB = HexPosBotRightOfCenter;
		VertexC = HexPosBotLeftOfCenter;
		return;
	}

	VertexA = HexPosAboveCenter + (Radius - 1) * UpRightVector;
	VertexB = HexPosBotRightOfCenter + (Radius - 1) * RightVector;
	VertexC = HexPosBotRightOfCenter + (Radius - 1) * DownRightVector;
	VertexD = HexPosBotLeftOfCenter + (Radius - 1) * DownLeftVector;
	VertexE = HexPosBotLeftOfCenter + (Radius - 1) * LeftVector;
	VertexF = HexPosAboveCenter + (Radius - 1) * UpLeftVector;
}

void FBoundsChecker::SetReverseTriangleVertices()
{
	static constexpr FCustomVector2D HexPosTopRightOfCenter = FCustomVector2D(0.5, 0.25);
	static constexpr FCustomVector2D HexPosBelowCenter = FCustomVector2D(0, -0.5);
	static constexpr FCustomVector2D HexPosTopLeftOfCenter = FCustomVector2D(-0.5, 0.25);
	if (Radius == 1)
	{
		VertexA = HexPosTopRightOfCenter;
		VertexB = HexPosBelowCenter;
		VertexC = HexPosTopLeftOfCenter;
		return;
	}

	VertexA = HexPosTopRightOfCenter + (Radius - 1) * UpRightVector;
	VertexB = HexPosTopRightOfCenter + (Radius - 1) * RightVector;
	VertexC = HexPosBelowCenter + (Radius - 1) * DownRightVector;
	VertexD = HexPosBelowCenter + (Radius - 1) * DownLeftVector;
	VertexE = HexPosTopLeftOfCenter + (Radius - 1) * LeftVector;
	VertexF = HexPosTopLeftOfCenter + (Radius - 1) * UpLeftVector;
}

void FBoundsChecker::SetVerticalDiamondVertices()
{
	static constexpr FCustomVector2D HexPosAboveCenter = FCustomVector2D(0, 0.75);
	static constexpr FCustomVector2D HexPosRightOfCenter = FCustomVector2D(0.5, 0);
	static constexpr FCustomVector2D HexPosBelowCenter = FCustomVector2D(0, -0.75);
	static constexpr FCustomVector2D HexPosLeftOfCenter = FCustomVector2D(-0.5, 0);

	if (Radius == 1)
	{
		VertexA = HexPosAboveCenter;
		VertexB = HexPosRightOfCenter;
		VertexC = HexPosBelowCenter;
		VertexD = HexPosLeftOfCenter;
		return;
	}

	VertexA = HexPosAboveCenter + (Radius - 1) * UpRightVector;
	VertexB = HexPosRightOfCenter + (Radius - 1) * RightVector;
	VertexC = HexPosBelowCenter + (Radius - 1) * DownRightVector;
	VertexD = HexPosBelowCenter + (Radius - 1) * DownLeftVector;
	VertexE = HexPosLeftOfCenter + (Radius - 1) * LeftVector;
	VertexF = HexPosAboveCenter + (Radius - 1) * UpLeftVector;
}

void FBoundsChecker::SetRightDiagonalDiamondVertices()
{
	static constexpr FCustomVector2D HexPosTopRightOfCenter = FCustomVector2D(0.75, 0.375);
	static constexpr FCustomVector2D HexPosBottomRightOfCenter = FCustomVector2D(0.25, -0.375);
	static constexpr FCustomVector2D HexPosBottomLeftOfCenter = FCustomVector2D(-0.75, -0.375);
	static constexpr FCustomVector2D HexPosTopLeftOfCenter = FCustomVector2D(-0.25, 0.375);

	if (Radius == 1)
	{
		VertexA = HexPosTopRightOfCenter;
		VertexB = HexPosBottomRightOfCenter;
		VertexC = HexPosBottomLeftOfCenter;
		VertexD = HexPosTopLeftOfCenter;
		return;
	}

	VertexA = HexPosTopRightOfCenter + (Radius - 1) * UpRightVector;
	VertexB = HexPosTopRightOfCenter + (Radius - 1) * RightVector;
	VertexC = HexPosBottomRightOfCenter + (Radius - 1) * DownRightVector;
	VertexD = HexPosBottomLeftOfCenter + (Radius - 1) * DownLeftVector;
	VertexE = HexPosBottomLeftOfCenter + (Radius - 1) * LeftVector;
	VertexF = HexPosTopLeftOfCenter + (Radius - 1) * UpLeftVector;
}

void FBoundsChecker::SetLeftDiagonalDiamondVertices()
{
	static constexpr FCustomVector2D HexPosTopRightOfCenter = FCustomVector2D(0.25, 0.375);
	static constexpr FCustomVector2D HexPosBottomRightOfCenter = FCustomVector2D(0.75, -0.375);
	static constexpr FCustomVector2D HexPosBottomLeftOfCenter = FCustomVector2D(-0.25, -0.375);
	static constexpr FCustomVector2D HexPosTopLeftOfCenter = FCustomVector2D(-0.75, 0.375);

	if (Radius == 1)
	{
		VertexA = HexPosTopRightOfCenter;
		VertexB = HexPosBottomRightOfCenter;
		VertexC = HexPosBottomLeftOfCenter;
		VertexD = HexPosTopLeftOfCenter;
		return;
	}

	VertexA = HexPosTopRightOfCenter + (Radius - 1) * UpRightVector;
	VertexB = HexPosBottomRightOfCenter + (Radius - 1) * RightVector;
	VertexC = HexPosBottomRightOfCenter + (Radius - 1) * DownRightVector;
	VertexD = HexPosBottomLeftOfCenter + (Radius - 1) * DownLeftVector;
	VertexE = HexPosTopLeftOfCenter + (Radius - 1) * LeftVector;
	VertexF = HexPosTopLeftOfCenter + (Radius - 1) * UpLeftVector;
}

bool FBoundsChecker::CheckWithinHexagon(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

bool FBoundsChecker::CheckWithinTriangle(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA || Position == VertexB || Position == VertexC; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

bool FBoundsChecker::CheckWithinReverseTriangle(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA || Position == VertexB || Position == VertexC; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

bool FBoundsChecker::CheckWithinVerticalDiamond(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA || Position == VertexB || Position == VertexC || Position == VertexD; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

bool FBoundsChecker::CheckWithinRightDiagonalDiamond(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA || Position == VertexB || Position == VertexC || Position == VertexD; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

bool FBoundsChecker::CheckWithinLeftDiagonalDiamond(const HexGeometry::FCustomVector2D& Position)
{
	if (Radius == 1)
		return Position == VertexA || Position == VertexB || Position == VertexC || Position == VertexD; //Special Case
	return CheckWithinHexagonGeometrical(Position);
}

//Helpers ------------------------------- Helpers ---------------------------------------- Helpers

double FBoundsChecker::GetTriangleArea(const HexGeometry::FCustomVector2D& A, const HexGeometry::FCustomVector2D& B,
                                       const HexGeometry::FCustomVector2D& C)
{
	return FMath::Abs((A.X * (B.Y - C.Y) + B.X * (C.Y - A.Y) + C.X * (A.Y - B.Y)) / 2.0);
}

bool FBoundsChecker::CheckWithinTriangleGeometrical(const FCustomVector2D& Position, const FCustomVector2D& A, const FCustomVector2D& B,
                                                    const FCustomVector2D& C)
{
	const double TotalArea = GetTriangleArea(A, B, C);

	const double AreaA = GetTriangleArea(Position, B, C);
	const double AreaB = GetTriangleArea(A, Position, C);
	const double AreaC = GetTriangleArea(A, B, Position);

	return FMath::Abs(TotalArea - (AreaA + AreaB + AreaC)) < 1e-9;
}

bool FBoundsChecker::CheckWithinHexagonGeometrical(const HexGeometry::FCustomVector2D& Position)
{
	//Must be in one of these 4 triangles if it is within the hexagon
	return CheckWithinTriangleGeometrical(Position, VertexA, VertexB, VertexC)
	|| CheckWithinTriangleGeometrical(Position, VertexA, VertexC, VertexD)
	|| CheckWithinTriangleGeometrical(Position, VertexA, VertexD, VertexE)
	|| CheckWithinTriangleGeometrical(Position, VertexA, VertexE, VertexF);
}
