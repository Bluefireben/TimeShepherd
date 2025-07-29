#include "CoreLogic/Villagers/Villager.h"

#include "CoreLogic/Villagers/VillagerController.h"
#include "GameFramework/FloatingPawnMovement.h"

AVillager::AVillager()
{
	CreateDefaultSubobject<USelectionComponent>("SelectionComponent");
	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>("FloatingPawnMovement");
	AIControllerClass = AVillagerController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AActor::SetActorTickEnabled(false);
}

void AVillager::Init(const ATileGridInterface* InitialTile, const FVillagerSpawnParams& SpawnParams)
{
	CurrentTile = InitialTile; //TODO TObjectPtr? Why not possible to init
	SetActorTickEnabled(true);
}

UUIData* AVillager::GetInfo()
{
	auto VillagerInfo = NewObject<UVillagerInfo>();
	return VillagerInfo;
}

void AVillager::AddResources(const UResourcePackage* Resources) const
{
	TransportedResources->Add(Resources);
}

void AVillager::TaskComplete()
{
	//TODO finish
	//City->GetTask(this);
}

void AVillager::IncreaseFrustration(const uint16 Amount)
{
	Frustration += Amount; //TODO Overflow
}

void AVillager::VerifyPath(ATileGridInterface* RemovedTile)
{
	//if (!CurrentPath.Contains(RemovedTile)) return;
	//TODO Refactor to check with CityGraph
	/*if (const auto NewPath = City->GetPath(CurrentTile, CurrentTask.TaskTile); !NewPath.IsEmpty()) //calculate new path
	{
		CurrentPath = NewPath;
		return;
	}
	*/
	//const auto TaskTuple = City->GetTask(this);
	//CurrentTask = TaskTuple.Key;
	//CurrentPath = TaskTuple.Value;
}

void AVillager::SetTask(USimpleTask* Task)
{
	if (const auto OrderTargetsTask = Cast<UOrderTargetsTask>(Task))
	{
		auto Targets = OrderTargetsTask->TargetTiles;
		OrderTargets(Targets);
		Cast<UMultiTargetTask>(CurrentTask)->ReorderTargets(Targets);
		PerformTaskStep();
	}
	else if (const auto WalkingTask = Cast<UWalkingTask>(Task))
	{
		const auto Target = WalkingTask->TargetTile;
		const auto Path = CurrentTile->ResolvePath(Target);
		AIController->SetPath(Path);
	}
	else if (const auto ResourcePickupTask = Cast<UResourcePickupTask>(Task))
	{
		const auto Storage = ResourcePickupTask->Storage;
		const auto RetrievalTicket = ResourcePickupTask->RetrievalTicket;
		TransportedResources->Add(Storage->Retrieve(RetrievalTicket));
		//TODO Wait ~1 sec?
		PerformTaskStep();
	} else if (const auto ResourceDropOffTask = Cast<UResourceDropOffTask>(Task))
	{
		const auto Storage = ResourceDropOffTask->Storage;
		Storage->Transfer(TransportedResources);
		PerformTaskStep();
	}
}

void AVillager::PerformTaskStep()
{
	const auto NextStep = CurrentTask->GetNextStep(); //TODO Check if done etc.
	SetTask(NextStep);
}

void AVillager::OrderTargets(TArray<const ATileGridInterface*>& Targets)
{
		//TODO Order Targets
}

void AVillager::PerformTask()
{
	auto Task = City->GetTask(CurrentTile);

	AIController->SetPath(CurrentTile->ResolvePath(nullptr)); //TODO TargetBuilding
}

void AVillager::Tick(const float DeltaSeconds)
{
	if (IsSleeping)
	{
		//TODO Add rest
	}
} 


UVillagerInfo::UVillagerInfo()
{
}
