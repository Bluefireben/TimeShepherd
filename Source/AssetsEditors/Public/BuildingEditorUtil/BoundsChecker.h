#pragma once
#include "BuildingAssets/TileData.h"

enum class ESelectionGeometry : uint8
{
	Hexagon,
	Triangle,
	ReverseTriangle,
	VerticalDiamond,
	RightDiagonalDiamond,
	LeftDiagonalDiamond
};

namespace HexGeometry
{
	class FCustomVector2D
	{
	public:
		constexpr FCustomVector2D() : X(0), Y(0) {}
		constexpr FCustomVector2D(const float InX, const float InY) : X(InX), Y(InY) {}

		constexpr FCustomVector2D(const FVector2D& Other);

		FCustomVector2D operator+(const FCustomVector2D& Other) const;
		FVector2D operator+(const FVector2D& Other) const;
		FCustomVector2D& operator=(const FCustomVector2D& Other);
		FCustomVector2D& operator=(const FVector2D& Other);
		bool operator==(const FCustomVector2D& Other) const;

		float X;
		float Y;
	};

	FVector2D operator+(const FVector2D& NormalVec2D, const FCustomVector2D& CustomVec2D);
	FCustomVector2D operator*(const float Factor, const FCustomVector2D& CustomVec2D);

	//Assume Width == Height == 1 for simplicity
	static constexpr auto UpRightVector = FCustomVector2D(0.5f, 0.75f);
	static constexpr auto RightVector = FCustomVector2D(1, 0);
	static constexpr auto DownRightVector = FCustomVector2D(0.5f, -0.75f);
	static constexpr auto DownLeftVector = FCustomVector2D(-0.5f, -0.75f);
	static constexpr auto LeftVector = FCustomVector2D(-1, 0);
	static constexpr auto UpLeftVector = FCustomVector2D(-0.5f, 0.75f);

	static FCustomVector2D GetNeighborVector(const uint8 RelativePosition)
	{
		switch (RelativePosition)
		{
		case 0: return UpRightVector;
		case 1: return RightVector;
		case 2: return DownRightVector;
		case 3: return DownLeftVector;
		case 4: return LeftVector;
		case 5: return UpLeftVector;
		default: return FCustomVector2D(0, 0); //Should never happen
		}
	}

	//Get UI Positions of each TileData fo use in BoundsChecker
	TArray<FVector2D> GetTilePositions(UTileData* CenterTileData, const FVector2D& CenterPosition);
	//Only for internal use
	void GetTilePositionsRec(TArray<FVector2D>& OutTilePositions, UTileData* CurTileData, const FVector2D& CurPosition, TArray<UTileData*>& VisitedTileData);
}


//Utility Class to help Selection Widgets with calculating MinRadius
class FBoundsChecker
{
public:
	static void Calibrate(const uint8 InRadius, const ESelectionGeometry InSelectionGeometry);
	//Returns true if Position is valid (inside geometry)
	static bool CheckPosition(const FVector2D& Position);

private:
	inline static uint8 Radius;
	inline static ESelectionGeometry SelectionGeometry;

	//Available Vertices, initialized top to bot (e.g. triangle only uses A, B and C)
	//Consecutive Vertices are adjacent
	inline static HexGeometry::FCustomVector2D VertexA;
	inline static HexGeometry::FCustomVector2D VertexB;
	inline static HexGeometry::FCustomVector2D VertexC;
	inline static HexGeometry::FCustomVector2D VertexD;
	inline static HexGeometry::FCustomVector2D VertexE;
	inline static HexGeometry::FCustomVector2D VertexF;

	static void SetHexagonVertices();
	static void SetTriangleVertices();
	static void SetReverseTriangleVertices();
	static void SetVerticalDiamondVertices();
	static void SetRightDiagonalDiamondVertices();
	static void SetLeftDiagonalDiamondVertices();

	static bool CheckWithinHexagon(const HexGeometry::FCustomVector2D& Position);
	static bool CheckWithinTriangle(const HexGeometry::FCustomVector2D& Position);
	static bool CheckWithinReverseTriangle(const HexGeometry::FCustomVector2D& Position);
	static bool CheckWithinVerticalDiamond(const HexGeometry::FCustomVector2D& Position);
	static bool CheckWithinRightDiagonalDiamond(const HexGeometry::FCustomVector2D& Position);
	static bool CheckWithinLeftDiagonalDiamond(const HexGeometry::FCustomVector2D& Position);

	//Helper Functions
	static double GetTriangleArea(const HexGeometry::FCustomVector2D& A, const HexGeometry::FCustomVector2D& B,
	                              const HexGeometry::FCustomVector2D& C);
	static bool CheckWithinTriangleGeometrical(const HexGeometry::FCustomVector2D& Position, const HexGeometry::FCustomVector2D& A,
	                                    const HexGeometry::FCustomVector2D& B, const
	                                    HexGeometry::FCustomVector2D& C);
	static bool CheckWithinHexagonGeometrical(const HexGeometry::FCustomVector2D& Position);
};
