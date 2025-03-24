#include "BuildingEditorUtil/HexButton.h"

FReply SHexButton::OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	if (IsInsideHexagon(MyGeometry, MouseEvent.GetScreenSpacePosition()))
	{
		return SButton::OnMouseButtonDown(MyGeometry, MouseEvent);
	}
	return FReply::Unhandled();
}

bool SHexButton::IsInsideHexagon(const FGeometry& MyGeometry, const FVector2D& ScreenSpacePosition)
{
	// Transform the click position into the local space of the button
	FVector2D LocalPosition = MyGeometry.AbsoluteToLocal(ScreenSpacePosition);

	// Calculate hexagon bounds
	const float Radius = MyGeometry.GetLocalSize().X / 2;
	const float Height = MyGeometry.GetLocalSize().Y;

	// Convert the point to a coordinate system with the hex center at (0, 0)
	LocalPosition -= FVector2D(Radius, Height / 2);

	// Check if Hit is inside Hexagon shape
	const float XCoord = FMath::Abs(LocalPosition.X);
	const float YCoord = FMath::Abs(LocalPosition.Y);
	return XCoord <= Radius && YCoord <= Radius * 0.866f && XCoord + YCoord * 0.5f <= Radius; //TODO Correct?
}
