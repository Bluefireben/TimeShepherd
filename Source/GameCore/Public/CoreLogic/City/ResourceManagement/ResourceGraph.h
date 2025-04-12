#pragma once
#pragma push_macro("check")
#undef check
#include <list>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/graph_traits.hpp>
#pragma pop_macro("check")

enum class EResourceType;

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
		FEdgeProperties() : capacity(0), cost(0), residual_capacity(0)
		{
		};

		FEdgeProperties(const int32_t InCapacity, const int32_t InCost) :
			capacity(InCapacity), cost(InCost), residual_capacity(-capacity)
		{
		}

		//Naming convention necessary for algorithm, otherwise a property map would be required
		int32_t capacity;
		int32_t cost;
		int32_t residual_capacity;
	};

	typedef boost::adjacency_list<
		boost::listS,
		boost::setS,
		boost::bidirectionalS,
		boost::property<boost::vertex_index_t, uint64_t>,
		boost::property<boost::edge_index_t, uint64_t, FEdgeProperties>
	> FGraph2;

	using MyEdgeDescriptor =
	boost::detail::edge_desc_impl<
		boost::bidirectional_tag,
		void*>; // Adjust tag based on your directedness

	// Now define the full graph type
	using FGraph = boost::adjacency_list<
		boost::listS,
		boost::listS,
		boost::bidirectionalS,
		boost::property<boost::vertex_index_t, std::size_t>,
		boost::property<
			boost::edge_capacity_t, double,
			boost::property<
				boost::edge_residual_capacity_t, double,
				boost::property<
					boost::edge_index_t, int32_t,
					boost::property<
						boost::edge_reverse_t, MyEdgeDescriptor, // Use the typedef
						boost::property<boost::edge_weight_t, double>
					>
				>
			>
		>
	>;

	typedef boost::graph_traits<FGraph>::vertex_descriptor FVertex;
	typedef boost::graph_traits<FGraph>::edge_descriptor FEdge;
	typedef std::function<int32_t(const void*, const void*)> FGetPathLengthDelegateType;
	static constexpr int16_t UNCAPPED = std::numeric_limits<int16_t>::max();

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
