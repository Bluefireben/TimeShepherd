#pragma once
#include "RotatableTileDataArray.h"
#include "Chaos/Pair.h"
#include "Enums/ConstructionEnums.h"
#include "CommonUtil/CustomLogs.h"

//TODO Rework this entire garbage, redistribute/delete typedefs
typedef uint16 PossibleGridSize;
typedef UE::Math::TVector2<uint8> FBuildingBounds;

class FConstructionUtility
{
public:
	///
	/// @param NeighborConnectionsMap 6 bit long bitmap storing where neighbors are with a 1
	/// @param CurrentRotation Value describing the road's current rotation, used for UX so the overlay keeps its rotation
	/// @return Tuple consisting of the new Type, the new Rotation, and a bool describing whether the mesh needs to be inverted (i.e. Scale -1)
	static TTuple<ERoadType, int16, bool> GetRoadTypeAndRotation(const uint8 NeighborConnectionsMap, int16 CurrentRotation);
	template<typename T> static TArray<T*> ResolveGraph(T* GraphEntryPoint);
	template<typename T1, typename T2> static TArray<T1*> ResolveGraphOnGrid(T1* GridEntryPoint, TArray<T2*> GraphData);

	static uint8 GetRotationStep(EConstructableType ConstructableType);

private:
	template<typename T> static void ResolveGraphInternal(TArray<T*>& OutNeighbors, T* CurGridNode);
	template <typename T1, typename T2> static uint8 ResolveGraphOnGridInternal(TArray<T1*>& OutNeighbors, T1* CurGridNode, TArray<T2*> GraphData,
	                                                             uint8& CurIndex);
};

template <typename T>
TArray<T*> FConstructionUtility::ResolveGraph(T* GraphEntryPoint)
{
	TArray<T*> Neighbors;
	ResolveGraphInternal(Neighbors, GraphEntryPoint);
	return Neighbors;
}

template <typename T1, typename T2>
TArray<T1*> FConstructionUtility::ResolveGraphOnGrid(T1* GridEntryPoint, TArray<T2*> GraphData)
{
	TArray<T1*> Neighbors;
	uint8 CurIndex = 0;
	//Return Empty Array if True => Returned 1 => Error. Else Return calculated Array
	return ResolveGraphOnGridInternal<T1>(Neighbors, GridEntryPoint, GraphData, CurIndex) ? TArray<T1*>() : Neighbors;
}

template <typename T>
void FConstructionUtility::ResolveGraphInternal(TArray<T*>& OutNeighbors, T* CurGridNode)
{
	OutNeighbors.Add(CurGridNode);
	for (auto Neighbor : CurGridNode.GetNeighbors())
	{
		if (Neighbor && !OutNeighbors.Contains(Neighbor))
		{
			ResolveGraph(OutNeighbors, Neighbor);
		}
	}
}

template <typename T1, typename T2>
uint8 FConstructionUtility::ResolveGraphOnGridInternal(TArray<T1*>& OutNeighbors, T1* CurGridNode, TArray<T2*> GraphData,
                                                       uint8& CurIndex)
{
	OutNeighbors.Add(CurGridNode);
	checkf(CurIndex < GraphData.Num(), TEXT("Index out of Bounds, GraphData is corrupted"))


	const auto CurGraphData = GraphData[CurIndex];

	for (uint8 NeighborPos = 0; NeighborPos < 6; NeighborPos++)
	{
		if (CurGraphData->Neighbors[NeighborPos])
		{
			auto Neighbor = CurGridNode->GetNeighbor(NeighborPos);
			if (!Neighbor) return 1;
			if(OutNeighbors.Contains(Neighbor)) continue;

			if(ResolveGraphOnGridInternal(OutNeighbors, Neighbor, GraphData, ++CurIndex)) //True == Returned 1 => Error
			{
				return 1;
			}
		}
	}

	return 0;
}
