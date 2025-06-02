#include "BuildingAssets/TileSpecificInfo.h"

#include "AssetsInterface/AssetDatabase.h"

TOptional<ERelativePosition> UWallTileInformation::GetConnectionPosition()
{
	return TOptional<ERelativePosition>(); //Null
}

void UConnectionInformation::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	const FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UConnectionInformation, ConnectionPieceType))
	{
		//ConnectionPieceMesh = (ConnectionPieceType, EMeshType::Preview); TODO
	}
	Super::PostEditChangeProperty(PropertyChangedEvent);
}
