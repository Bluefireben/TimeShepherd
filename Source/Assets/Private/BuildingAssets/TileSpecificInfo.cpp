#include "BuildingAssets/TileSpecificInfo.h"

#include "AssetsInterface/AssetDatabase.h"

TOptional<ERelativePosition> UWallTileInformation::GetConnectionPosition()
{
	return TOptional<ERelativePosition>(); //Null
}

TOptional<ERelativePosition> UTileWithConnectionInformation::GetConnectionPosition()
{
	return ConnectionPosition.GetValue();
}

void UTileWithConnectionInformation::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	const FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UTileWithConnectionInformation, ConnectionPieceType))
	{
		ConnectionPieceMesh = UAssetDatabase::GetConnectionPieceMesh(ConnectionPieceType, EMeshType::Preview);
	}
	Super::PostEditChangeProperty(PropertyChangedEvent);
}
