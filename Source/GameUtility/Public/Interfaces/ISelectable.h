#pragma once
#include "UObject/Interface.h"
#include "ISelectable.generated.h"

UENUM(BlueprintType)
enum class EUIWindowType : uint8
{
	Uninitialized,
	Basic,
	ConstructionSite,
	WorkBuilding,
	Housing,
	Church,
	Villager
};

UCLASS(BlueprintType, Abstract)
class GAMEUTILITY_API UUIData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	EUIWindowType UIWindowType = EUIWindowType::Uninitialized;
};

//TODO Organize the abstraction layers
UCLASS(BlueprintType)
class GAMEUTILITY_API UGeneralObjectInfo : public UUIData
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	FString Name;
	UPROPERTY(BlueprintReadOnly)
	FString Description;
};


UINTERFACE(MinimalAPI, NotBlueprintable, BlueprintType)
class USelectable : public UInterface
{
	GENERATED_BODY()
};

class GAMEUTILITY_API ISelectable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	virtual UUIData* GetInfo() { return NewObject<UUIData>(); }

	FString Tooltip;
	FString Description;
};
