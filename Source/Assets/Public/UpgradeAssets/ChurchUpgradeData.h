#pragma once
#include "Engine/DataAsset.h"

#include "ChurchUpgradeData.generated.h"

UCLASS()
class ASSETS_API UChurchUpgradeData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	int Test;
};
