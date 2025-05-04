#include "Interfaces/ObjectSelection.h"

void USelectionComponent::Init(UStaticMesh* StaticMesh)
{
	StaticMeshComponent = Cast<UStaticMeshComponent>(GetOwner()->AddComponentByClass(
		UStaticMeshComponent::StaticClass(), false, FTransform::Identity, false));
	StaticMeshComponent->SetCollisionResponseToChannel(ECC_GameTraceChannel2, ECR_Block);
	StaticMeshComponent->SetStaticMesh(StaticMesh);
}
