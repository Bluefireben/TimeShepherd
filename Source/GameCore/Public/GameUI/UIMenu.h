#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "UIMenu.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UUIMenu : public UInterface
{
	GENERATED_BODY()
};

/**
 * An interface for UI menus
 */
class GAMECORE_API IUIMenu
{
	GENERATED_BODY()

public:
	void Open();
	void Close();
};