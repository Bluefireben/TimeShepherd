#include "CoreLogic/City/ResourceManagement/ResourceGraph.h"
#pragma push_macro("check")
#include <ranges>
#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"
#pragma pop_macro("check")
/*
void FResourceGraph::AddBidirectionalEdge(FVertex u, FVertex v,
                                          int32_t capacity, int32_t cost,
                                          boost::unordered_map<FEdge, FEdge>& reverseMap)
{
	const auto ForwardEdge = boost::add_edge(u, v, Graph).first;
	Graph[ForwardEdge] = FEdgeProperties{capacity, cost};

	const auto ReverseEdge = boost::add_edge(v, u, Graph).first;
	Graph[ReverseEdge] = FEdgeProperties{0, -cost}; // Zero capacity for reverse

	reverseMap[ForwardEdge] = ReverseEdge;
	reverseMap[ReverseEdge] = ForwardEdge;
}
*/

std::list<std::tuple<void*, void*, int32_t>> FResourceGraph::CalculateMinCostFlow()
{
	FixIndexMap();
	
	std::vector<double> Capacities(num_edges(Graph));
	std::vector<double> Costs(num_edges(Graph));
	std::vector<double> Residuals(num_edges(Graph));
	

	for (auto [EdgeIterator, EdgeIteratorEnd] = boost::edges(Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
	{
		const auto Edge = *EdgeIterator;
		//const size_t Idx = boost::get(boost::edge_index, Graph, Edge);
		//Capacities[Idx] = Graph[Edge].capacity;
		//Residuals[Idx] = Graph[Edge].residual_capacity;
		//Costs[Idx] = Graph[Edge].cost;
	}

	//boost::get(boost::edge_index, Graph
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

	
	boost::successive_shortest_path_nonnegative_weights(
		Graph,
		Source,
		Sink,
		boost::capacity_map(CapacityMap)
		.residual_capacity_map(ResidualMap)
		.weight_map(WeightMap)
		.reverse_edge_map(AssocReverseEdgeMap)
		.vertex_index_map(IndexMap)
		.predecessor_map(PredecessorMap)
		.distance_map(DistanceMap)
	);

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

void FResourceGraph::AddBuilding(const void* WorkBuilding, const int32_t Throughput)
{
	(Throughput > 0 ? Producers : Consumers)[WorkBuilding] = Throughput;
	const auto BuildingVertex = boost::add_vertex(Graph);
	BuildingVertices[WorkBuilding] = BuildingVertex;
	ReverseVerticesMap[BuildingVertex] = WorkBuilding;
	const auto CurIndex = OpenVertexIndices.empty() ? NextIndex++ :
		[=, this]{const auto OpenIndex = OpenVertexIndices.front(); OpenVertexIndices.pop_front(); return OpenIndex;}();
	boost::put(IndexMap, BuildingVertex, CurIndex);
	ConnectBuilding(WorkBuilding, Throughput > 0 ? EProductionType::Producer : EProductionType::Consumer);
}

void FResourceGraph::RemoveBuilding(const void* WorkBuilding)
{
	const auto TargetVertex = BuildingVertices[WorkBuilding];
	
	Producers.erase(WorkBuilding);
	Consumers.erase(WorkBuilding);
	BuildingVertices.erase(WorkBuilding);
	ReverseVerticesMap.erase(TargetVertex);

	OpenVertexIndices.emplace_back(boost::get(boost::vertex_index, Graph, TargetVertex));
	ClearVertex(WorkBuilding);
	boost::remove_vertex(TargetVertex, Graph);
}

void FResourceGraph::UpdateBuildingThroughput(const void* WorkBuilding, const std::unordered_map<EResourceType, int32_t>& Throughput)
{
	//Assume resource type in map and throughput != 0, otherwise Manager would've just removed the building
	const auto NewThroughput = Throughput.at(ResourceType);
	const auto ProductionType = Producers.contains(WorkBuilding) ? EProductionType::Producer : EProductionType::Consumer;
	if (ProductionType == EProductionType::Producer)
	{
		const auto CachedThroughput = Producers[WorkBuilding];
		if (CachedThroughput == NewThroughput) return;
		if (NewThroughput > 0)
		{
			UpdateThroughputCommon(WorkBuilding, ProductionType, NewThroughput);
		} else //Swap From Producer to Consumer
		{
			Producers.erase(WorkBuilding);
			Consumers[WorkBuilding] = -NewThroughput;
			ClearVertex(WorkBuilding);
			ConnectBuilding(WorkBuilding, EProductionType::Consumer);
		}
	} else
	{
		const auto CachedThroughput = Consumers[WorkBuilding];
		if (CachedThroughput == NewThroughput) return;
		if (NewThroughput < 0)
		{
			UpdateThroughputCommon(WorkBuilding, ProductionType, NewThroughput);
		} else //Swap From Consumer to Producer
		{
			Consumers.erase(WorkBuilding);
			Producers[WorkBuilding] = -NewThroughput;
			ClearVertex(WorkBuilding);
			ConnectBuilding(WorkBuilding, EProductionType::Producer);
		}
	}
}

void FResourceGraph::UpdateDistance(const void* Producer, const void* Consumer, const int32_t NewDistance)
{
	const auto TargetEdge = boost::edge(BuildingVertices.at(Producer), BuildingVertices.at(Consumer), Graph).first;
	auto& TargetEdgeProperties = boost::get(boost::edge_bundle, Graph)[TargetEdge];
	//TargetEdgeProperties.cost = NewDistance;
}

void FResourceGraph::UpdateThroughputCommon(const void* WorkBuilding, const EProductionType ProductionType,
                                            const int32_t NewThroughput)
{
	const auto BuildingVertex = BuildingVertices[WorkBuilding];
	const auto TargetEdge = ProductionType == EProductionType::Producer
		                        ? boost::edge(Source, BuildingVertex, Graph).first
		                        : boost::edge(BuildingVertex, Sink, Graph).first;

	auto& TargetEdgeProperties = boost::get(boost::edge_bundle, Graph)[TargetEdge];
	//TargetEdgeProperties.capacity = NewThroughput;
}

void FResourceGraph::ClearVertex(const void* WorkBuilding)
{
	const auto BuildingVertex = BuildingVertices[WorkBuilding];

	for (auto [EdgeIterator, EdgeIteratorEnd] = boost::out_edges(BuildingVertex, Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
	{
		const auto Edge = *EdgeIterator;
		boost::remove_edge(Edge, Graph);
		ReverseEdgeMap.erase(Edge);
	}

	for (auto [EdgeIterator, EdgeIteratorEnd] = boost::in_edges(BuildingVertex, Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
	{
		const auto Edge = *EdgeIterator;
		boost::remove_edge(Edge, Graph);
		ReverseEdgeMap.erase(Edge);
	}
}

void FResourceGraph::ConnectBuilding(const void* Building, const EProductionType ProductionType)
{
	const auto BuildingVertex = BuildingVertices[Building];

	if (ProductionType == EProductionType::Producer)
	{
		AddBidirectionalEdge(Source, BuildingVertex, Producers[Building], 0, ReverseEdgeMap);
		for (const auto Consumer : Consumers | std::views::keys)
		{
			const auto ConsumerVertex = BuildingVertices[Consumer];
			const auto PathLength = GetPathLengthDelegate(Building, Consumer);
			if (PathLength == 0) continue;
			AddBidirectionalEdge(BuildingVertex, ConsumerVertex, UNCAPPED, PathLength, ReverseEdgeMap);
		}
	} else //Consumer
	{
		AddBidirectionalEdge(BuildingVertex, Sink, Consumers[Building], 0, ReverseEdgeMap);
		for (const auto Producer : Producers | std::views::keys)
		{
			const auto ProducerVertex = BuildingVertices[Producer];
			const auto PathLength = GetPathLengthDelegate(Building, Producer);
			if (PathLength == 0) continue;
			AddBidirectionalEdge(ProducerVertex, BuildingVertex, UNCAPPED, PathLength, ReverseEdgeMap);
		}
	}
}

void FResourceGraph::FixIndexMap()
{
	if (OpenVertexIndices.size() == 0)
	{
		return;
	}

	for (const auto OpenIndex : OpenVertexIndices)
	{
		for (const auto Vertex : ReverseVerticesMap | std::views::keys)
		{
			if (boost::get(IndexMap, Vertex) <= ReverseVerticesMap.size()) continue;
			boost::put(IndexMap, Vertex, OpenIndex);
			break;
		}
	}
}
