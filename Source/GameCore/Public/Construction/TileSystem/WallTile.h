#pragma once
#include "BuildingTile.h"
#include "Logging/LogCategory.h"
#include "Logging/LogVerbosity.h"
#include "Logging/LogMacros.h"
#include "WallTile.generated.h"

UCLASS()
class GAMECORE_API AWallTile : public ABuildingTile
{
	GENERATED_BODY()
public:
	virtual bool CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, ERelativePosition RelativePosition) override;
	virtual void AddNeighborPreview(ERelativePosition RelativePosition) override;
	virtual void RemoveNeighborPreview() const override;
	virtual void HandleConnectionLogic(ATileGridInterface* OtherTile, ERelativePosition RelativePosition) override;
	virtual ETileType GetTileType() const override;
};
