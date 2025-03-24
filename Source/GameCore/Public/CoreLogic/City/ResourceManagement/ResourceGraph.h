#pragma once
#include "Construction/Buildings/WorkBuilding.h"
#include <boost/graph/use_mpi.hpp>
#include "boost/graph/distributed/adjacency_list.hpp"
#include <boost/graph/graph_traits.hpp>

class FResourceGraph
{
public:
	explicit FResourceGraph(const EResourceType InResourceType) : ResourceType(InResourceType) {}

	//TODO Add Buildings and subscribe
	//FResourceGraph Merge(const FResourceGraph& Other);  <- Use when merging cities, not required for a while
	void CalculateMinCostFlow();

	TMap<const AWorkBuilding*, int32> WorkBuildings;
private:
	const EResourceType ResourceType;

	//Graph stuff

	struct FEdgeProperties
	{
		//Naming convention necessary for algorithm, otherwise a property map would be required
		double capacity = 0;
		double cost = 1;
		double residual_capacity = 0;
	};

	typedef boost::adjacency_list<boost::vecS, boost::vecS, boost::undirectedS, boost::no_property, FEdgeProperties> FGraph;
	typedef boost::graph_traits<FGraph>::vertex_descriptor FVertex;
	typedef boost::graph_traits<FGraph>::edge_descriptor FEdge;
};
