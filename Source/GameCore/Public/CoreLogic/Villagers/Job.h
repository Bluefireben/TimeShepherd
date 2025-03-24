#pragma once
#include "CoreMinimal.h"

class FJob
{
public:
};

FORCEINLINE uint32 GetTypeHash(const FJob& Job)
{
	return FCrc::MemCrc32(&Job, sizeof Job);
}
