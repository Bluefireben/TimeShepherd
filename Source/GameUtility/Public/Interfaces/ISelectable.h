#pragma once
#include "CommonUtil/CustomLogs.h"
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

DECLARE_DELEGATE(UIFunction)

UCLASS(BlueprintType, Abstract)
class GAMEUTILITY_API UUIData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	EUIWindowType UIWindowType = EUIWindowType::Uninitialized;

	TMap<FName, UIFunction> UIFunctions; //Name -> Function
	void BindDelegates(UObject* Object, TArray<const char*> FunctionNames)
	{
		for (const auto FunctionName : FunctionNames)
		{
			const auto FNameFunctionName = FName(FunctionName);
			if (const auto Function = Object->FindFunction(FNameFunctionName))
			{
				UIFunctions[FNameFunctionName] = UIFunction::CreateLambda([=]
				{
					if (!Object) return;
					Object->ProcessEvent(Function, nullptr);
				});
			} else
			{
				LOG(LogTemp, Warning, "Invalid Function name") //TODO Logerror
			}
		}
	}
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
