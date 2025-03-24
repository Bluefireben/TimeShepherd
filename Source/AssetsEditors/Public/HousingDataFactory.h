#pragma once
#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "HousingDataFactory.generated.h"

UCLASS()
class UHousingDataFactory : public UFactory
{
	GENERATED_BODY()

public:
	UHousingDataFactory();
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
