#pragma once
#include "ConstructableData.h"
#include "RoadData.generated.h"

UCLASS(BlueprintType)
class ASSETS_API URoadData : public UConstructableData
{
GENERATED_BODY()
public:
	URoadData();
	virtual ~URoadData() override = default;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> PreviewConnectionPieceMeshes;

	UPROPERTY(EditAnywhere)
	TMap<EConnectionPieceType, UStaticMesh*> FinishedConnectionPieceMeshes;

	UPROPERTY(EditAnywhere)
	TMap<ERoadType, UStaticMesh*> RoadTypePreviewMeshes;

	UPROPERTY(EditAnywhere)
	TMap<ERoadType, UStaticMesh*> RoadTypeFinalMeshes;

};
