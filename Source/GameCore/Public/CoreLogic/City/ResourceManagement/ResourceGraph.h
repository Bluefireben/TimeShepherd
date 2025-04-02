#pragma once
#include "CoreMinimal.h"
#pragma push_macro("check")
#undef check
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>
#pragma pop_macro("check")

enum class EResourceType;
class AWorkBuilding;

class FResourceGraph
{
public:
	explicit FResourceGraph(const EResourceType InResourceType) : ResourceType(InResourceType) {}

	//TODO Add Buildings and subscribe
	//FResourceGraph Merge(const FResourceGraph& Other);  <- Use when merging cities, not required for a while
	void CalculateMinCostFlow();

	TMap<const AWorkBuilding*, int> Producers;
	TMap<const AWorkBuilding*, int> Consumers;
private:
	const EResourceType ResourceType;

	//Graph stuff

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
	boost::vecS,
	boost::vecS,
	boost::directedS,
	boost::no_property,
	boost::property<boost::edge_index_t, std::size_t, FEdgeProperties>  // Added edge index
	> FGraph;
	typedef boost::graph_traits<FGraph>::vertex_descriptor FVertex;
	typedef boost::graph_traits<FGraph>::edge_descriptor FEdge;


	static void AddBidirectionalEdge(FGraph& Graph, FVertex u, FVertex v,
	                                 double capacity, double cost,
	                                 boost::unordered_map<FEdge, FEdge>& reverseMap);
};