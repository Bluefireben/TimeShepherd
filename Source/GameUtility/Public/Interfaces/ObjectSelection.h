#pragma once
#include "CommonUtil/CustomLogs.h"
#include "UObject/Interface.h"
#include "ObjectSelection.generated.h"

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

UENUM(BlueprintType)
enum class EUIFunctionType : uint8
{
	Destroy,
	PlaceBuilding
};

DECLARE_DELEGATE(UIFunction)

UCLASS(BlueprintType, Abstract)
class GAMEUTILITY_API UUIData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	EUIWindowType UIWindowType = EUIWindowType::Uninitialized;

	TMap<EUIFunctionType, UIFunction> UIFunctions;

	template<typename UserClass>
	void BindFunctions(UserClass* ObjectContext, TMap<EUIFunctionType, void(UserClass::*)()> Functions)
	{
		for (auto [FunctionType, Function] : Functions)
		{
			UIFunctions.Add(FunctionType);
			UIFunctions[FunctionType].BindUObject(ObjectContext, Function);
		}
	}

	UFUNCTION(BlueprintCallable)
	void CallFunction(const EUIFunctionType UIFunctionType)
	{
		UIFunctions[UIFunctionType].Execute();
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

UCLASS(ClassGroup="Object Selection")
class GAMEUTILITY_API USelectionComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	//Initializes StaticMesh-RootComponent
	void Init(UStaticMesh* StaticMesh);

	UPROPERTY()
	UStaticMeshComponent* StaticMeshComponent;
};

UINTERFACE(NotBlueprintable, BlueprintType)
class USelectable : public UInterface
{
	GENERATED_BODY()
};

class GAMEUTILITY_API ISelectable
{
	GENERATED_BODY()
public:

	ISelectable()
	{

	}

	UFUNCTION(BlueprintCallable)
	virtual UUIData* GetInfo() { return NewObject<UUIData>(); }

	FString Tooltip;
	FString Description;
};
