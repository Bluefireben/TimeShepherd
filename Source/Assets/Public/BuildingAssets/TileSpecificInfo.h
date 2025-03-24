#pragma once
#include "Engine/StaticMesh.h"

#include "Enums/PositionalEnums.h"
#include "TileSpecificInfo.generated.h"

class ATile;

UENUM()
enum class EConnectionPieceType : uint8
{
	ConstructionSiteEntrance,
	Walkway,
	Industrial
};

UCLASS(Within="TileData")
class ASSETS_API UOptionalTileData : public UObject
{
	GENERATED_BODY()
};

UCLASS(Within="TileData")
class ASSETS_API UAllowedTilesToPlaceOnInformation : public UOptionalTileData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<ATile>> AllowedTilesToPlaceOn; //Add other special conditions if needed
};

UCLASS(Within="TileData")
class ASSETS_API UConnectionInformation : public UOptionalTileData
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ERelativePosition> ConnectionPosition; //Wrapped because not an enum class
	UPROPERTY(EditAnywhere)
	EConnectionPieceType ConnectionPieceType;
};

UCLASS(Within="TileData")
class ASSETS_API UTileSpecificInformation : public UObject
{
	GENERATED_BODY()

public:
	virtual TOptional<ERelativePosition> GetConnectionPosition() PURE_VIRTUAL(UTileSpecificInformation::GetConnectionPosition(),
	                                                                          return TOptional<ERelativePosition>(););
};

UCLASS(Within="TileData")
class ASSETS_API UWallTileInformation : public UTileSpecificInformation
{
	GENERATED_BODY()

public:
	virtual TOptional<ERelativePosition> GetConnectionPosition() override;
};

UCLASS(Within="TileData")
class ASSETS_API UTileWithConnectionInformation : public UTileSpecificInformation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ERelativePosition> ConnectionPosition;

	UPROPERTY()
	TObjectPtr<UStaticMesh> ConnectionPieceMesh;

	virtual TOptional<ERelativePosition> GetConnectionPosition() override;

	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

private:
	UPROPERTY(EditAnywhere)
	EConnectionPieceType ConnectionPieceType;
};

/* Not Necessary for now

UCLASS(Within="TileData")
class ASSETS_API UEntryTileInformation : public UTileSpecificInformation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ERelativePosition> EntryPosition;

	UPROPERTY(EditAnywhere)
	EConnectionPieceType ConnectionPieceType;

	virtual bool HasConnection() override
	{
		return true;
	}
};

UCLASS(Within="TileData")
class ASSETS_API UInputTileInformation : public UTileSpecificInformation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ERelativePosition> InputPosition;

	UPROPERTY(EditAnywhere)
	EConnectionPieceType ConnectionPieceType;

	virtual bool HasConnection() override
	{
		return true;
	}
};

UCLASS(Within="TileData")
class ASSETS_API UOutputTileInformation : public UTileSpecificInformation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TEnumAsByte<ERelativePosition> OutputPosition;

	UPROPERTY(EditAnywhere)
	EConnectionPieceType ConnectionPieceType;

	virtual bool HasConnection() override
	{
		return true;
	}
};

*/
