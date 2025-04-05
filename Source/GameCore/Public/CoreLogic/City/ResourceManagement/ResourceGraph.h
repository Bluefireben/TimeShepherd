#pragma once
#include "CoreMinimal.h"
#pragma push_macro("check")
#undef check
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>

#include "Construction/Buildings/WorkBuilding.h"
#pragma pop_macro("check")

enum class EResourceType;
class AWorkBuilding;

enum class EProductionType
{
	Producer,
	Consumer
};

class FResourceGraph
{
	//Type definitions
	struct FEdgeProperties
	{
		FEdgeProperties() : capacity(0), cost(0), residual_capacity(0) {};
		FEdgeProperties(const double InCapacity, const double InCost) :
			capacity(InCapacity), cost(InCost), residual_capacity(-capacity) {}

		//Naming convention necessary for algorithm, otherwise a property map would be required
		double capacity;
		double cost;
		double residual_capacity;
	};
	
	typedef boost::adjacency_list<
		boost::listS,
		boost::listS,
		boost::bidirectionalS,
		boost::no_property,
		boost::property<boost::edge_index_t, std::size_t, FEdgeProperties>
		> FGraph;
	typedef boost::graph_traits<FGraph>::vertex_descriptor FVertex;
	typedef boost::graph_traits<FGraph>::edge_descriptor FEdge;
	#define UNCAPPED MAX_int16

public:
	explicit FResourceGraph(const EResourceType InResourceType) : ResourceType(InResourceType) {}

	TMap<const AWorkBuilding*, int> Producers;
	TMap<const AWorkBuilding*, int> Consumers;
	
	//TODO Add Buildings and subscribe
	//FResourceGraph Merge(const FResourceGraph& Other);  <- Use when merging cities, not required for a while
	void CalculateMinCostFlow();

	void AddBuilding(AWorkBuilding* WorkBuilding, const int32 Throughput);
	void RemoveBuilding(const AWorkBuilding* WorkBuilding);
	void UpdateBuildingThroughput(AWorkBuilding* WorkBuilding, const TMap<EResourceType, int32>& Throughput);

private:
	void UpdateThroughputCommon(const AWorkBuilding* WorkBuilding, EProductionType ProductionType, const int32 NewThroughput);
	void ClearVertex(const AWorkBuilding* WorkBuilding);
	void ConnectBuilding(AWorkBuilding* WorkBuilding, EProductionType ProductionType);
	
	const EResourceType ResourceType;
	FGraph Graph;
	FVertex Source;
	FVertex Sink;
	TMap<AWorkBuilding*, FVertex> BuildingVertices;
	TMap<FVertex, AWorkBuilding*> ReverseVerticesMap;

	boost::unordered_map<FEdge, FEdge> ReverseEdgeMap;
	
	void AddBidirectionalEdge(FVertex u, FVertex v, double capacity, double cost,
		boost::unordered_map<FEdge, FEdge>& reverseMap);
};
//TODO Store Graph properly and only modify parts when they change?
