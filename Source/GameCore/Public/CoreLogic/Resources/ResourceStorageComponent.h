#pragma once
#include "CoreLogic/Resources/ResourceStorages.h"
#include "ResourceStorageComponent.generated.h"

class UCity;

UENUM()
enum class EResourceStorageType
{
	Input,
	Output,
	AnyAccess
};

UCLASS()
class UResourceStorageComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	void Init(const ATileGridInterface* AccessPoint, const std::initializer_list<TPair<EResourceStorageType, uint32>>& InStorages, UCity* City);

	UPROPERTY()
	TMap<EResourceStorageType, UStationaryResourceStorage*> Storages;
};
