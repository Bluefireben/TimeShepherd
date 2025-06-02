#include "AssetsInterface/AssetDatabase.h"
#include "UObject/ConstructorHelpers.h"

#include "AssetsInterface/AssetDirectory.h"

UAssetDatabase::UAssetDatabase()
{
	AssetDatabase = ConstructorHelpers::FObjectFinder<UAssetDirectory>(AssetDirectoryPath).Object;
}

UBuildingData* UAssetDatabase::GetBuildingData(const EBuildingType BuildingType) const
{
	const auto BuildingDictionary = AssetDatabase->BuildingDictionary;
	if (!CheckContains(BuildingDictionary, BuildingType))
	{
		return nullptr;
	}
	return BuildingDictionary[BuildingType];
}

UStaticMesh* UAssetDatabase::GetConnectionPieceMesh(const EConnectionPieceType ConnectionPieceType, const EMeshType MeshType) const
{
	const auto ConnectionPieceMeshDictionary = MeshType == EMeshType::Preview
		                                           ? AssetDatabase->PreviewConnectionPieceMeshes
		                                           : AssetDatabase ->FinishedConnectionPieceMeshes;
	if (!CheckContains(ConnectionPieceMeshDictionary, ConnectionPieceType)) return nullptr;

	return ConnectionPieceMeshDictionary[ConnectionPieceType];
}

UMaterialInterface* UAssetDatabase::GetValidityMaterial(const bool IsValid) const
{
	return IsValid ? AssetDatabase->ValidPlacementMaterial : AssetDatabase->InvalidPlacementMaterial;
}

URecipeData* UAssetDatabase::GetRecipe(const ERecipeType RecipeType) const
{
	return nullptr;
}

URoadData* UAssetDatabase::GetRoadData(const uint8 Level) const
{
	return AssetDatabase->RoadDictionary[Level];
}

template <typename KeyType, typename ValueType>
bool UAssetDatabase::CheckContains(const TMap<KeyType, ValueType>& Map, const KeyType& Key)
{
	if (Map.Contains(Key)) return true;

	//TODO Debug information
	return false;
}
