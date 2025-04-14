#include "AssetsInterface/AssetDatabase.h"
#include "UObject/ConstructorHelpers.h"
#include "GameUtility/Public/CommonUtil/CustomLogs.h"

#include "AssetsInterface/AssetDirectory.h"

void UAssetDatabase::EnsureInstance()
{
	if (Instance->IsValidLowLevel()) return;
	//if (Instance) return;
	Instance = NewObject<UAssetDatabase>();
	Instance->AddToRoot();
}

UAssetDatabase::UAssetDatabase()
{
	AssetDatabase = ConstructorHelpers::FObjectFinder<UAssetDirectory>(AssetDirectoryPath).Object;
}

UConstructableData* UAssetDatabase::GetConstructableData(const EConstructableType ConstructableType)
{
	EnsureInstance();

	const auto AssetDatabase = Instance->AssetDatabase;

	const auto ConstructableDictionary = AssetDatabase->ConstructableDictionary;
	if (!CheckContains(ConstructableDictionary, ConstructableType))
	{
		return nullptr;
	}
	LOG_DEBUG("ConstructableData: %p", ConstructableDictionary[ConstructableType])
	LOG_DEBUG("Len Tiles: %d", ConstructableDictionary[ConstructableType]->Tiles.Num())
	return ConstructableDictionary[ConstructableType];
}

UStaticMesh* UAssetDatabase::GetConnectionPieceMesh(const EConnectionPieceType ConnectionPieceType, const EMeshType MeshType)
{
	EnsureInstance();

	const auto AssetDatabase = Instance->AssetDatabase;
	const auto ConnectionPieceMeshDictionary = MeshType == EMeshType::Preview
		                                           ? AssetDatabase->PreviewConnectionPieceMeshes
		                                           : AssetDatabase ->FinishedConnectionPieceMeshes;
	if (!CheckContains(ConnectionPieceMeshDictionary, ConnectionPieceType)) return nullptr;

	return ConnectionPieceMeshDictionary[ConnectionPieceType];
}

UStaticMesh* UAssetDatabase::GetRoadTypeMesh(const ERoadType RoadType, const EMeshType MeshType)
{
	EnsureInstance();

	const auto AssetDatabase = Instance->AssetDatabase;
	const auto RoadTypeDictionary = MeshType == EMeshType::Preview
		                                ? AssetDatabase->RoadTypePreviewMeshes
		                                : AssetDatabase->RoadTypeFinalMeshes;
	if (!CheckContains(RoadTypeDictionary, RoadType)) return nullptr;

	return RoadTypeDictionary[RoadType];
}

UStaticMesh* UAssetDatabase::GetConstructionSiteMesh(const EConstructableType ConstructableType)
{
	EnsureInstance();

	const auto AssetDatabase = Instance->AssetDatabase;
	const auto ConstructionSiteDictionary = AssetDatabase->ConstructionSiteMeshes;
	if (!CheckContains(ConstructionSiteDictionary, ConstructableType)) return nullptr;

	return ConstructionSiteDictionary[ConstructableType];
}

UMaterialInterface* UAssetDatabase::GetValidityMaterial(const bool IsValid)
{
	EnsureInstance();

	const auto AssetDatabase = Instance->AssetDatabase;
	return IsValid ? AssetDatabase->ValidPlacementMaterial : AssetDatabase->InvalidPlacementMaterial;
}

URecipeData* UAssetDatabase::GetRecipe(const ERecipeType RecipeType)
{
	EnsureInstance();
	return nullptr;
}

template <typename KeyType, typename ValueType>
bool UAssetDatabase::CheckContains(const TMap<KeyType, ValueType>& Map, const KeyType& Key)
{
	if (Map.Contains(Key)) return true;

	//TODO Debug information
	return false;
}
