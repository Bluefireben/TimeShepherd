#include "CoreLogic/City/ResourceManagement/ResourceGraph.h"
#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"

void FResourceGraph::CalculateMinCostFlow()
{
	FGraph Graph;

	const auto Source = boost::add_vertex(Graph);
	const auto Sink = boost::add_vertex(Graph);

	TMap<const AWorkBuilding*, FVertex> WorkBuildingVertices;

	//Connect Producers and Consumers to Source and Sink
	for (auto [WorkBuilding, TurnOver] : WorkBuildings)
	{
		auto CurVertex = boost::add_vertex(Graph);
		WorkBuildingVertices.Add(WorkBuilding, CurVertex);

		const auto SourceOrSink = TurnOver >= 0 ? Source : Sink;
		const auto SourceOrSinkEdge = boost::add_edge(CurVertex, SourceOrSink, Graph).first;
		Graph[SourceOrSinkEdge].capacity = TurnOver >= 0 ? TurnOver : -TurnOver;
		Graph[SourceOrSinkEdge].cost = 0;
	}

	const auto WorkBuildingsArray = WorkBuildings.Array();
	const auto WorkBuildingsNum = WorkBuildingsArray.Num();

	//Connect Producers and Consumers with each other
	for (int X = 0; X < WorkBuildingsNum; X++)
	{
		const auto WorkBuilding = WorkBuildingsArray[X].Key;
		const auto CurVertex = WorkBuildingVertices[WorkBuilding];
		for (int Y = WorkBuildingsNum - 1; Y > X; Y--) //Iterate from end until last uniterated index -> avoid duplicates
		{
			const auto [OtherWorkBuilding, OtherTurnOver] = WorkBuildingsArray[Y];
			const auto Path = WorkBuilding->GetPath(OtherWorkBuilding);
			if (Path.IsEmpty()) continue;
			const auto CurEdge = boost::add_edge(CurVertex, WorkBuildingVertices[OtherWorkBuilding], Graph).first;
			Graph[CurEdge].capacity = OtherTurnOver;
			Graph[CurEdge].cost = Path.Num();
		}
	}

	boost::successive_shortest_path_nonnegative_weights(Graph, Source, Sink);



	//TODO Read residual capacities and assign resource distribution
}
