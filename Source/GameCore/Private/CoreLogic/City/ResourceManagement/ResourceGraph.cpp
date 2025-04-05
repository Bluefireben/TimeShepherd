#include "CoreLogic/City/ResourceManagement/ResourceGraph.h"
#include "Construction/Buildings/WorkBuilding.h"
#pragma push_macro("check")
#undef check
#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"
#include "boost/graph/find_flow_cost.hpp"
#include "boost/property_map/function_property_map.hpp"
#include "boost/safe_numerics/concept/integer.hpp"
#include "Runtime/TraceLog/standalone_epilogue.h"
#pragma pop_macro("check")

void FResourceGraph::AddBidirectionalEdge(FVertex u, FVertex v,
                                          double capacity, double cost,
                                          boost::unordered_map<FEdge, FEdge>& reverseMap)
{
	const auto ForwardEdge = boost::add_edge(u, v, Graph).first;
	Graph[ForwardEdge] = FEdgeProperties{capacity, cost};

	const auto ReverseEdge = boost::add_edge(v, u, Graph).first;
	Graph[ReverseEdge] = FEdgeProperties{0, -cost}; // Zero capacity for reverse

	reverseMap[ForwardEdge] = ReverseEdge;
	reverseMap[ReverseEdge] = ForwardEdge;
}

void FResourceGraph::CalculateMinCostFlow()
{
	Graph = FGraph(); //Reset Graph
	boost::unordered_map<FEdge, FEdge> ReverseEdgeMap;

	Source = boost::add_vertex(Graph);
	Sink = boost::add_vertex(Graph);

	TMap<const AWorkBuilding*, FVertex> WorkBuildingVertices;

	//Connect Producers and Consumers to Source and Sink
	for (auto [Producer, Production] : Producers)
	{
		auto CurVertex = boost::add_vertex(Graph);
		WorkBuildingVertices.Add(Producer, CurVertex);

		AddBidirectionalEdge(Source, CurVertex, Production, 0, ReverseEdgeMap);
	}

	for (auto [Consumer, Demand] : Consumers)
	{
		auto CurVertex = boost::add_vertex(Graph);
		WorkBuildingVertices.Add(Consumer, CurVertex);

		AddBidirectionalEdge(CurVertex, Sink, Demand, 0, ReverseEdgeMap);
	}

	const auto ProducersArray = Producers.Array();
	const auto ConsumersArray = Consumers.Array();

	//Connect Producers and Consumers with each other
	for (const auto [Producer, Production] : Producers)
	{
		const auto ProducerVertex = WorkBuildingVertices[Producer];
		for (const auto [Consumer, Demand] : Consumers)
		{
			const auto ConsumerVertex = WorkBuildingVertices[Consumer];
			const auto Path = Producer->GetPath(Consumer); //TODO Store elsewhere to avoid include?
			if (Path.IsEmpty()) continue;
			AddBidirectionalEdge(ProducerVertex, ConsumerVertex, Production, Path.Num(), ReverseEdgeMap);
		}
	}

	std::vector<double> capacities(num_edges(Graph));
	std::vector<double> costs(num_edges(Graph));
	std::vector<double> residuals(num_edges(Graph));

	auto edges = boost::edges(Graph);
	for (auto eit = edges.first; eit != edges.second; ++eit)
	{
		size_t idx = boost::get(boost::edge_index, Graph, *eit);
		capacities[idx] = Graph[*eit].capacity;
		residuals[idx] = Graph[*eit].residual_capacity;
		costs[idx] = Graph[*eit].cost;
	}

	auto capacity_map = boost::make_iterator_property_map(capacities.begin(), boost::get(boost::edge_index, Graph));
	auto residual_map = boost::make_iterator_property_map(residuals.begin(), boost::get(boost::edge_index, Graph));
	auto weight_map = boost::make_iterator_property_map(costs.begin(), boost::get(boost::edge_index, Graph));
	auto reverse_edge_map = boost::make_assoc_property_map(ReverseEdgeMap);

	boost::successive_shortest_path_nonnegative_weights(
		Graph,
		Source,
		Sink,
		boost::capacity_map(capacity_map)
		.residual_capacity_map(residual_map)
		.weight_map(weight_map)
		.reverse_edge_map(reverse_edge_map)
	);

	for (auto [EdgeIterator, EdgeIteratorEnd] = boost::edges(Graph); EdgeIterator != EdgeIteratorEnd; ++EdgeIterator)
	{
		const auto Edge = *EdgeIterator;

		FVertex u = boost::source(Edge, Graph);
		FVertex v = boost::target(Edge, Graph);
		if (u == Source || v == Source || u == Sink || v == Sink)
			continue;

		const auto Flow = Graph[Edge].capacity - Graph[Edge].residual_capacity;
		if (Flow == 0) continue;

		// Find the buildings connected by this edge
		const AWorkBuilding* CurProducer = nullptr;
		const AWorkBuilding* CurConsumer = nullptr;
		//TODO Split WorkBuildingVertices into COnsumer and Producer
		for (const auto& [Producer, Vertex] : WorkBuildingVertices)
		{
			if (Vertex == u) CurProducer = Producer;
		}

		for (const auto& [Consumer, Vertex] : WorkBuildingVertices)
		{
			if (Vertex == v) CurConsumer = Consumer;
		}
	}
}

void FResourceGraph::AddBuilding(AWorkBuilding* WorkBuilding, const int32 Throughput)
{
	(Throughput > 0 ? Producers : Consumers).Add(WorkBuilding, Throughput);
	
	ConnectBuilding(WorkBuilding, Throughput > 0 ? EProductionType::Producer : EProductionType::Consumer);
}

void FResourceGraph::RemoveBuilding(const AWorkBuilding* WorkBuilding)
{
	const auto TargetVertex = BuildingVertices[WorkBuilding];
	
	Producers.Remove(WorkBuilding);
	Consumers.Remove(WorkBuilding);
	BuildingVertices.Remove(WorkBuilding);
	ReverseVerticesMap.Remove(TargetVertex);

	ClearVertex(WorkBuilding);
	boost::remove_vertex(TargetVertex, Graph);
}

void FResourceGraph::UpdateBuildingThroughput(AWorkBuilding* WorkBuilding, const TMap<EResourceType, int32>& Throughput)
{
	//Assume resource type in map and throughput != 0, otherwise Manage would've just removed the building
	const auto NewThroughput = Throughput[ResourceType];
	const auto ProductionType = Producers.Contains(WorkBuilding) ? EProductionType::Producer : EProductionType::Consumer;
	if (ProductionType == EProductionType::Producer)
	{
		const auto CachedThroughput = Producers[WorkBuilding];
		if (CachedThroughput == NewThroughput) return;
		if (NewThroughput > 0)
		{
			UpdateThroughputCommon(WorkBuilding, ProductionType, NewThroughput);
		} else //Swap From Producer to Consumer
		{
			Producers.Remove(WorkBuilding);
			Consumers.Add(WorkBuilding, -NewThroughput);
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
			Consumers.Remove(WorkBuilding);
			Producers.Add(WorkBuilding, -NewThroughput);
			ClearVertex(WorkBuilding);
			ConnectBuilding(WorkBuilding, EProductionType::Producer);
		}
	}
}

void FResourceGraph::UpdateThroughputCommon(const AWorkBuilding* WorkBuilding, const EProductionType ProductionType,
                                            const int32 NewThroughput)
{
	const auto BuildingVertex = BuildingVertices[WorkBuilding];
	const auto TargetEdge = ProductionType == EProductionType::Producer
		                        ? boost::edge(Source, BuildingVertex, Graph).first
		                        : boost::edge(BuildingVertex, Sink, Graph).first;

	auto& TargetEdgeProperties = boost::get(boost::edge_bundle, Graph)[TargetEdge];
	TargetEdgeProperties.capacity = NewThroughput;
}

void FResourceGraph::ClearVertex(const AWorkBuilding* WorkBuilding)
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

void FResourceGraph::ConnectBuilding(AWorkBuilding* WorkBuilding, const EProductionType ProductionType)
{
	void* BuildingVertex;
	if (!BuildingVertices.Contains(WorkBuilding))
	{
		BuildingVertex = boost::add_vertex(Graph);
		BuildingVertices.Add(WorkBuilding, BuildingVertex);
		ReverseVerticesMap.Add(BuildingVertex, WorkBuilding);
	} else
	{
		BuildingVertex = BuildingVertices[WorkBuilding];
	}

	if (ProductionType == EProductionType::Producer)
	{
		AddBidirectionalEdge(Source, BuildingVertex, Producers[WorkBuilding], 0, ReverseEdgeMap);
		for (const auto [Consumer, Demand] : Consumers)
		{
			const auto ConsumerVertex = BuildingVertices[Consumer];
			const auto Path = WorkBuilding->GetPath(Consumer);
			if (Path.IsEmpty()) continue;
			AddBidirectionalEdge(BuildingVertex, ConsumerVertex, UNCAPPED, Path.Num(), ReverseEdgeMap);
		}
	} else //Consumer
	{
		AddBidirectionalEdge(WorkBuilding, Sink, Consumers[WorkBuilding], 0, ReverseEdgeMap);
		for (const auto [Producer, Production] : Producers)
		{
			const auto ProducerVertex = BuildingVertices[Producer];
			const auto Path = WorkBuilding->GetPath(Producer);
			if (Path.IsEmpty()) continue;
			AddBidirectionalEdge(ProducerVertex, BuildingVertex, UNCAPPED, Path.Num(), ReverseEdgeMap);
		}
	}

	
}
