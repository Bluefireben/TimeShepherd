#pragma once
#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "RoadDataFactory.generated.h"

UCLASS()
class URoadDataFactory : public UFactory
{
	GENERATED_BODY()

public:
	URoadDataFactory();
	virtual ~URoadDataFactory() override = default;
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};