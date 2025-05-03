#include "Interfaces/ObjectSelection.h"

void USelectionComponent::Init(UStaticMesh* StaticMesh) const
{
	const auto StaticMeshComponent = NewObject<UStaticMeshComponent>(GetOwner(), "StaticMeshComponent");
	StaticMeshComponent->SetupAttachment(GetOwner()->GetRootComponent());
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	StaticMeshComponent->SetStaticMesh(StaticMesh);
	StaticMeshComponent->RegisterComponent();
}
