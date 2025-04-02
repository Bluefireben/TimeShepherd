#include "CoreLogic/City/ResourceManagement/ResourceGraph.h"
#include "Construction/Buildings/WorkBuilding.h"
#pragma push_macro("check")
#undef check
#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"
#include "boost/graph/find_flow_cost.hpp"
#include "boost/property_map/function_property_map.hpp"
#include "boost/safe_numerics/concept/integer.hpp"
#pragma pop_macro("check")

void FResourceGraph::AddBidirectionalEdge(FGraph& Graph, FVertex u, FVertex v,
						 double capacity, double cost,
						 boost::unordered_map<FEdge, FEdge>& reverseMap)
{
	// Add forward edge
	auto e1 = boost::add_edge(u, v, Graph).first;
	Graph[e1] = FEdgeProperties{capacity, cost};

	// Add reverse edge
	auto e2 = boost::add_edge(v, u, Graph).first;
	Graph[e2] = FEdgeProperties{0, -cost}; // Zero capacity for reverse

	// Store mapping
	reverseMap[e1] = e2;
	reverseMap[e2] = e1;
}

void FResourceGraph::CalculateMinCostFlow()
{
	FGraph Graph = FGraph();
	boost::unordered_map<FEdge, FEdge> reverseEdgeMap;

	const auto Source = boost::add_vertex(Graph);
	const auto Sink = boost::add_vertex(Graph);

	TMap<const AWorkBuilding*, FVertex> WorkBuildingVertices;

	//Connect Producers and Consumers to Source and Sink
	for (auto [Producer, Production] : Producers)
	{
		auto CurVertex = boost::add_vertex(Graph);
		WorkBuildingVertices.Add(Producer, CurVertex);

		AddBidirectionalEdge(Graph, Source, CurVertex, Production, 0, reverseEdgeMap);
	}

	for (auto [Consumer, Demand] : Consumers)
	{
		auto CurVertex = boost::add_vertex(Graph);
		WorkBuildingVertices.Add(Consumer, CurVertex);

		AddBidirectionalEdge(Graph, CurVertex, Sink, Demand, 0, reverseEdgeMap);
	}

	const auto ProducersArray = Producers.Array();
	const auto ConsumersArray = Consumers.Array();

	//Connect Producers and Consumers with each other
	for (const auto [Producer, Production] : Producers)
	{
		const auto ProducerVertex = WorkBuildingVertices[Producer]; //TODO Split into consumers and producers -> reduce edges
		for (const auto [Consumer, Demand] : Consumers) //Iterate from end until last uniterated index -> avoid duplicates
		{
			const auto ConsumerVertex = WorkBuildingVertices[Consumer];
			const auto Path = Producer->GetPath(Consumer); //TODO Store elsewhere to avoid include?
			if (Path.IsEmpty()) continue;
			AddBidirectionalEdge(Graph, ProducerVertex, ConsumerVertex, Production, Path.Num(), reverseEdgeMap);
		}
	}

	// Using boost::iterator_property_map instead
	std::vector<double> capacities(num_edges(Graph));
	std::vector<double> costs(num_edges(Graph));
	std::vector<double> residuals(num_edges(Graph));

	// Fill vectors
	auto edges = boost::edges(Graph);
	for (auto eit = edges.first; eit != edges.second; ++eit) {
		size_t idx = boost::get(boost::edge_index, Graph, *eit);
		capacities[idx] = Graph[*eit].capacity;
		residuals[idx] = Graph[*eit].residual_capacity;
		costs[idx] = Graph[*eit].cost;
	}

	// Create property maps
	auto capacity_map = boost::make_iterator_property_map(capacities.begin(), boost::get(boost::edge_index, Graph));
	auto residual_map = boost::make_iterator_property_map(residuals.begin(), boost::get(boost::edge_index, Graph));
	auto weight_map = boost::make_iterator_property_map(costs.begin(), boost::get(boost::edge_index, Graph));
	auto reverse_edge_map = boost::make_assoc_property_map(reverseEdgeMap);

	// 5. Run algorithm
	boost::successive_shortest_path_nonnegative_weights(
		Graph,
		Source,
		Sink,
		boost::capacity_map(capacity_map)
		.residual_capacity_map(residual_map)
		.weight_map(weight_map)
		.reverse_edge_map(reverseEdgeMap)
	);

	//TODO Read residual capacities and assign resource distribution
}
