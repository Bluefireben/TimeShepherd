#include "CoreLogic/City/ResourceManagement/ResourceGraph.h"
#include "boost/graph/successive_shortest_path_nonnegative_weights.hpp"
#include "boost/graph/find_flow_cost.hpp"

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
		
		const auto CurEdge = TurnOver >= 0 ? boost::add_edge(CurVertex, Sink, Graph).first
			: boost::add_edge(Source, CurVertex, Graph).first;
		
		Graph[CurEdge].capacity =  FMath::Abs(TurnOver);
		Graph[CurEdge].cost = 0;
	}

	const auto WorkBuildingsArray = WorkBuildings.Array();
	const auto WorkBuildingsNum = WorkBuildingsArray.Num();

	//Connect Producers and Consumers with each other
	for (int X = 0; X < WorkBuildingsNum; X++)
	{
		const auto WorkBuilding = WorkBuildingsArray[X].Key;
		const auto CurVertex = WorkBuildingVertices[WorkBuilding]; //TODO Split into consumers and producers -> reduce edges
		for (int Y = WorkBuildingsNum - 1; Y > X; Y--) //Iterate from end until last uniterated index -> avoid duplicates
		{
			const auto [OtherWorkBuilding, OtherTurnOver] = WorkBuildingsArray[Y];
			const auto Path = WorkBuilding->GetPath(OtherWorkBuilding);
			if (Path.IsEmpty()) continue;
			const auto CurEdgeDir1 = boost::add_edge(CurVertex, WorkBuildingVertices[OtherWorkBuilding], Graph).first;
			const auto CurEdgeDir2 = boost::add_edge(CurVertex, WorkBuildingVertices[OtherWorkBuilding], Graph).first;
			Graph[CurEdgeDir1].capacity = OtherTurnOver;
			Graph[CurEdgeDir2].capacity = OtherTurnOver;
			Graph[CurEdgeDir1].cost = Path.Num();
			Graph[CurEdgeDir2].cost = Path.Num();
		}
	}

	boost::successive_shortest_path_nonnegative_weights<FGraph>(Graph, Source, Sink);



	//TODO Read residual capacities and assign resource distribution
}
