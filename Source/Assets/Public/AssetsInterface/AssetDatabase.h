#pragma once
#include "BuildingAssets/ConstructableData.h"
#include "Engine/StaticMesh.h"

#include "RecipeAssets/RecipeData.h"
#include "AssetDatabase.generated.h"

enum class EBuildingSize : uint8;
enum class ERecipeType;
enum class ERoadType : uint8;
enum class EConstructableType : uint8;
enum class EConnectionPieceType : uint8;
class UBuildingData;
class UAssetDirectory;

enum class EMeshType
{
	Preview,
	Final
};

UCLASS()
class ASSETS_API UAssetDatabase : public UObject
{
	GENERATED_BODY()

public:
	UAssetDatabase();

	static UConstructableData* GetConstructableData(const EConstructableType ConstructableType);
	static UStaticMesh* GetConnectionPieceMesh(const EConnectionPieceType ConnectionPieceType, const EMeshType MeshType);
	static UStaticMesh* GetRoadTypeMesh(const ERoadType RoadType, const EMeshType MeshType);
	static UStaticMesh* GetConstructionSiteMesh(EConstructableType ConstructableType);
	static UMaterialInterface* GetValidityMaterial(bool IsValid);
	static URecipeData* GetRecipe(const ERecipeType RecipeType);


private:
	static void EnsureInstance();
	inline static UAssetDatabase* Instance = nullptr;

	UPROPERTY()
	TObjectPtr<UAssetDirectory> AssetDatabase;

	template<typename KeyType, typename ValueType>
	static bool CheckContains(const TMap<KeyType, ValueType>& Map, const KeyType& Key);
};