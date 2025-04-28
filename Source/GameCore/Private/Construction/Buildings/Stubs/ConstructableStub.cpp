#include "Construction/Buildings/Stubs/ConstructableStub.h"

#include "AssetsInterface/AssetDatabase.h"

AConstructableStub::AConstructableStub()
{
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Root Component"));
	RootComponent = StaticMeshComponent;
}

void AConstructableStub::Destroyed()
{
	for (const auto ModifiedTilePreview : ModifiedTilePreviews)
	{
		ModifiedTilePreview.ModifiedTile->RemoveNeighborPreview();
	}
	Super::Destroyed();
}

void AConstructableStub:: Init(UConstructableData* InConstructableData)
{
	ConstructableData = InConstructableData;
}

TTuple<UStaticMesh*, FRotator> AConstructableStub::GetFinalMeshAndRotation() const
{
	return {GetFinalMesh(), GetActorRotation()};
}

void AConstructableStub::UpdatePosition(const TArray<AGridHex*>& Hexes, const bool IsNewPositionValid)
{
	for (const auto [ModifiedTile, Index, Position] : ModifiedTilePreviews)
	{
		ModifiedTile->RemoveNeighborPreview();
	}
	ModifiedTilePreviews.Empty();
}

void AConstructableStub::DisplayValidity(const bool IsValid) const
{
	StaticMeshComponent->SetMaterial(0, UAssetDatabase::GetValidityMaterial(IsValid));
}

UStaticMesh* AConstructableStub::GetMesh() const
{
	return StaticMeshComponent->GetStaticMesh();
}
