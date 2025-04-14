#pragma once
#pragma warning(push)
#pragma warning(disable:4701)
#pragma warning(push)
#pragma warning(disable:4703)

#pragma push_macro("check")
#undef check
#include <list>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>

#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"
#pragma pop_macro("check")

enum class EResourceType;

enum class EProductionType
{
	Producer,
	Consumer
};

class FResourceGraph
{
	struct FEdgeProperties;
	//Type definitions

	typedef boost::adjacency_list<
		boost::listS,
		boost::setS,
		boost::bidirectionalS,
		boost::property<boost::vertex_index_t, uint64_t>,
		FEdgeProperties
	> FGraph;

	struct FEdgeProperties
	{
		FEdgeProperties() : capacity_t(0), edge_weight_t(0), residual_capacity_t(0)
		{
		};

		FEdgeProperties(const int32_t InCapacity, const int32_t InCost) :
			capacity_t(InCapacity), edge_weight_t(InCost), residual_capacity_t(capacity_t), edge_reverse_t()
		{
		}

		//Naming convention necessary for algorithm, otherwise a property map would be required
		int32_t capacity_t;
		int32_t edge_weight_t;
		int32_t residual_capacity_t;
		FGraph::edge_descriptor edge_reverse_t;
	};

	typedef boost::graph_traits<FGraph>::vertex_descriptor FVertex;
	typedef boost::graph_traits<FGraph>::edge_descriptor FEdge;
	typedef std::function<int32_t(const void*, const void*)> FGetPathLengthDelegateType;
	static constexpr int16_t UNCAPPED = std	::numeric_limits<int16_t>::max();

public:
	FResourceGraph(const FGetPathLengthDelegateType& InGetPathLengthDelegate, const EResourceType InResourceType)
		: GetPathLengthDelegate(InGetPathLengthDelegate), ResourceType(InResourceType)
	{
		Graph = FGraph();
		Source = boost::add_vertex(Graph);
		Sink = boost::add_vertex(Graph);
		NextIndex = 0;
		IndexMap = boost::get(boost::vertex_index, Graph);
	}

	std::unordered_map<const void*, int> Producers;
	std::unordered_map<const void*, int> Consumers;
	//TODO Have mincostflow prefer routing everything over a single producer instead of combining multiple
	//FResourceGraph Merge(const FResourceGraph& Other);  <- Use when merging cities, not required for a while
	std::list<std::tuple<void*, void*, int32_t>> CalculateMinCostFlow();

	void AddBuilding(const void* WorkBuilding, int32_t Throughput);
	void RemoveBuilding(const void* WorkBuilding);
	void UpdateBuildingThroughput(const void* WorkBuilding,
	                              const std::unordered_map<EResourceType, int32_t>& Throughput);
	void UpdateDistance(const void* Producer, const void* Consumer, int32_t NewDistance);

private:
	void UpdateThroughputCommon(const void* WorkBuilding, EProductionType ProductionType, int32_t NewThroughput);
	void ClearVertex(const void* WorkBuilding);
	void ConnectBuilding(const void* Building, EProductionType ProductionType);
	void FixIndexMap();

	const FGetPathLengthDelegateType GetPathLengthDelegate;
	const EResourceType ResourceType;
	FGraph Graph;
	FVertex Source;
	FVertex Sink;
	std::unordered_map<const void*, FVertex> BuildingVertices;
	std::unordered_map<FVertex, const void*> ReverseVerticesMap;
	boost::property_map<FGraph, boost::vertex_index_t>::type IndexMap;
	std::list<int64_t> OpenVertexIndices;
	int64_t NextIndex;

	boost::unordered_map<FEdge, FEdge> ReverseEdgeMap;

	void AddBidirectionalEdge(FVertex u, FVertex v, int32_t capacity, int32_t cost,
	                          boost::unordered_map<FEdge, FEdge>& reverseMap);
};


inline std::list<std::tuple<void*, void*, int32_t>> FResourceGraph::CalculateMinCostFlow()
{
	FixIndexMap();

	/*
	std::vector<double> Capacities(num_edges(Graph));
	std::vector<double> Costs(num_edges(Graph));
	std::vector<double> Residuals(num_edges(Graph));


	for (auto [EdgeIterator, EdgeIteratorEnd] = boost::edges(Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
	{
		const auto Edge = *EdgeIterator;
		const size_t Idx = boost::get(boost::edge_index, Graph, Edge);
		Capacities[Idx] = Graph[Edge].capacity;
		Residuals[Idx] = Graph[Edge].residual_capacity;
		Costs[Idx] = Graph[Edge].cost;
	}

	auto CapacityMap = boost::make_iterator_property_map(Capacities.begin(), boost::get(boost::edge_index, Graph));
	const auto ResidualMap = boost::make_iterator_property_map(Residuals.begin(), boost::get(boost::edge_index, Graph));
	const auto WeightMap = boost::make_iterator_property_map(Costs.begin(), boost::get(boost::edge_index, Graph));
	const auto AssocReverseEdgeMap = boost::make_assoc_property_map(ReverseEdgeMap);

	std::vector<FGraph::edge_descriptor> PredecessorContainer(BuildingVertices.size());
	std::ranges::fill(PredecessorContainer, FGraph::edge_descriptor());
	const auto PredecessorMap = boost::make_iterator_property_map(PredecessorContainer.begin(), IndexMap);

	std::vector<double> DistanceContainer(BuildingVertices.size());
	std::ranges::fill(DistanceContainer, 0);
	const auto DistanceMap = boost::make_iterator_property_map(DistanceContainer.begin(), IndexMap);
	*/

	std::map<FGraph::edge_descriptor, int> ResidualMap;
	boost::associative_property_map<std::map<FGraph::edge_descriptor, int> > out(ResidualMap);

	boost::successive_shortest_path_nonnegative_weights(Graph, Source, Sink,
		capacity_map(boost::get(&FEdgeProperties::capacity_t, Graph))
		.reverse_edge_map(boost::get(&FEdgeProperties::edge_reverse_t, Graph))
		.weight_map(boost::get(&FEdgeProperties::edge_weight_t, Graph))
		.residual_capacity_map(out)
		.vertex_index_map(IndexMap));

	std::list<std::tuple<void*, void*, int32_t>> FlowMap;

	/*
	for (const auto Producer : Producers | std::views::keys)
	{
		const auto Vertex = BuildingVertices.at(Producer);
		for (auto [EdgeIterator, EdgeIteratorEnd] = boost::out_edges(Vertex, Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
		{
			const auto Edge = *EdgeIterator;

			const auto Flow = Graph[Edge].capacity - Graph[Edge].residual_capacity;
			if (Flow == 0) continue;

			const auto Consumer = ReverseVerticesMap.at(boost::target(Edge, Graph));

			FlowMap.emplace_back(const_cast<void*>(Producer), const_cast<void*>(Consumer), Flow);
		}
	}
	*/
	return FlowMap;
}
#pragma warning(pop)
#pragma warning(pop)