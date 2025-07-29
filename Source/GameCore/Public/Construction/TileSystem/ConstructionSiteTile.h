#pragma once
#include "BuildingTile.h"

class AConstructionSiteTile final : public ABuildingTile
{
public:
	virtual void Init(const UTileData* TileData, const ERelativePosition InFacingDirection) override;
	virtual bool CanConnect(const TSubclassOf<ATileGridInterface> OtherTileClass, const ERelativePosition RelativePosition) override;
private:
	TSubclassOf<ATileGridInterface> BuildingTileType;
};
