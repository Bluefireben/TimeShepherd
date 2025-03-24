#pragma once
#include "SlateBasics.h"
#include "SlateExtras.h"

class SHexButton final : public SButton
{
public:
	SLATE_BEGIN_ARGS(SHexButton)
		{

		}

	SLATE_END_ARGS()

	// Override OnMouseButtonDown to add custom hit-testing
	virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

private:
	// Function to check if a point is within a hexagon shape
	static bool IsInsideHexagon(const FGeometry& MyGeometry, const FVector2D& ScreenSpacePosition);
};
