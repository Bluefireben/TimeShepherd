#pragma once
#include "BuildingAssets/ConstructableData.h"
#include "BuildingAssets/RoadData.h"
#include "Engine/StaticMesh.h"

#include "RecipeAssets/RecipeData.h"
#include "AssetDatabase.generated.h"

enum class EBuildingSize : uint8;
enum class ERecipeType;
enum class ERoadType : uint8;
enum class EBuildingType : uint8;
enum class EConnectionPieceType : uint8;
class UBuildingData;
class UAssetDirectory;

enum class EMeshType
{
	Preview,
	Final
};

UCLASS()
class ASSETS_API UAssetDatabase : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UAssetDatabase();

	UBuildingData* GetBuildingData(const EBuildingType BuildingType) const;
	UStaticMesh* GetConnectionPieceMesh(const EConnectionPieceType ConnectionPieceType, const EMeshType MeshType) const;
	UMaterialInterface* GetValidityMaterial(bool IsValid) const;
	URecipeData* GetRecipe(const ERecipeType RecipeType) const;
	URoadData* GetRoadData(const uint8 Level) const;


private:
	UPROPERTY()
	TObjectPtr<UAssetDirectory> AssetDatabase;

	template<typename KeyType, typename ValueType>
	static bool CheckContains(const TMap<KeyType, ValueType>& Map, const KeyType& Key);
};