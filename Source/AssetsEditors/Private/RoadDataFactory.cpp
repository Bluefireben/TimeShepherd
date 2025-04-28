#include "RoadDataFactory.h"
#include "BuildingAssets/RoadData.h"

URoadDataFactory::URoadDataFactory()
{
	SupportedClass = URoadData::StaticClass();
	bCreateNew = true;
}

UObject* URoadDataFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, const FName InName, const EObjectFlags Flags, UObject* Context,
												FFeedbackContext* Warn)
{
	return NewObject<URoadData>(InParent, InClass, InName, Flags, Context);
}