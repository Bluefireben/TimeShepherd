#pragma once
#include "Enums/ConstructionEnums.h"
#include "TileSpecificInfo.h"
#include "TileGridInterface.h"
#include "TileData.generated.h"

class AGridHex;

UENUM()
enum EOptionalTileDataType : uint8
{
	Uninitialized = 0b0,
	AllowedToPlaceOnTiles = 0b1,
	HasConnection = 0b10
};

UCLASS()
class ASSETS_API UTileData : public UObject
{
	GENERATED_BODY()

public:
	UTileData();

	UPROPERTY(EditAnywhere)
	TSubclassOf<ATileGridInterface> TileType;

	UPROPERTY(EditAnywhere)
	TMap<ETerrainType, bool> LegalTerrains;

	UPROPERTY(EditAnywhere, Instanced)
	TMap<TEnumAsByte<EOptionalTileDataType>, UOptionalTileData*> OptionalTileData;

	UPROPERTY()
	TArray<UTileData*> Neighbors; //0 = TopRight, counting clockwise until 5

	UPROPERTY()
	uint8 OptionalTileDataFlags;

	TArray<ETerrainType> GetLegalTerrains() const;
	bool IsValidPlacement(const AGridHex* GridSquare) const;

	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

private:
	UPROPERTY()
	TMap<TEnumAsByte<EOptionalTileDataType>, UOptionalTileData*> CachedOptionalTileData;

	void OnAddKeyToOptionalTileData();
	void OnRemoveKeyFromOptionalTileData();
	void OnSetKeyOrValueInOptionalTileData();

	UOptionalTileData* CreateOptionalTileDataObject(EOptionalTileDataType OptionalTileDataType);
	void ResetOptionalTileDataFlags();
};
