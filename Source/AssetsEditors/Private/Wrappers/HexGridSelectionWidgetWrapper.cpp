#include "Wrappers/HexGridSelectionWidgetWrapper.h"

#include "SelectionWidgets/HexagonHexSelectionWidget.h"
#include "SelectionWidgets/LeftDiagonalDiamondHexSelectionWidget.h"
#include "SelectionWidgets/TriangleHexSelectionWidget.h"
#include "SelectionWidgets/ReverseTriangleHexSelectionWidget.h"
#include "SelectionWidgets/RightDiagonalDiamondHexSelectionWidget.h"
#include "SelectionWidgets/VerticalDiamondHexSelectionWidget.h"
#include "Widgets/Input/SNumericEntryBox.h"


void SHexGridSelectionWidgetWrapper::Construct(const FArguments& InArgs)
{
	BuildingData = InArgs._BuildingData;;
	OnTileSelectionChanged = InArgs._OnTileSelectionChanged;
	Radius = GetMinimumRadius();

	ChildSlot
	[
		SNew(SGridPanel)
		+ SGridPanel::Slot(0, 0)
		[
			SAssignNew(RadiusSlider, SSlider)
			.StepSize(1)
			.MinValue(Radius)
			.MaxValue(SHexGridSelectionWidget::MaxRadius)
			.Value_Lambda([this] { return Radius; })
			.OnValueChanged_Lambda([this](const float NewRadius)
			{
				Radius = FMath::RoundToInt(NewRadius);
				RedrawGrid();
			})
		]
		+ SGridPanel::Slot(1, 0)
		[
			SNew(SNumericEntryBox<uint8>)
			                             .IsEnabled(false) //Readonly
			                             .Value_Lambda([this] { return Radius; })
		]
		+ SGridPanel::Slot(0, 1)
		[
			SAssignNew(GridBox, SBox)
		]
	];

	if (Radius != SHexGridSelectionWidget::MaxRadius)
		Radius++; //Add some extra space for usability
	RedrawGrid();
}

void SHexGridSelectionWidgetWrapper::OnModifyTileStructure()
{
	CurrentSelectionWidget->UpdateBuildingData();
	const auto NewMinRadius = GetMinimumRadius();
	RadiusSlider->SetMinAndMaxValues(NewMinRadius, SHexGridSelectionWidget::MaxRadius);
	RedrawGrid();
}

uint8 SHexGridSelectionWidgetWrapper::GetMinimumRadius() const
{
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::Center:
		return SHexagonHexSelectionWidget::GetMinimumRadius(BuildingData);
	case EPositionInHex::NorthEastCorner:
	case EPositionInHex::SouthCorner:
	case EPositionInHex::NorthWestCorner:
		return STriangleHexSelectionWidget::GetMinimumRadius(BuildingData);
	case EPositionInHex::NorthCorner:
	case EPositionInHex::SouthEastCorner:
	case EPositionInHex::SouthWestCorner:
		return SReverseTriangleHexSelectionWidget::GetMinimumRadius(BuildingData);
	case EPositionInHex::NorthEastEdge:
	case EPositionInHex::SouthWestEdge:
		return SLeftDiagonalDiamondHexSelectionWidget::GetMinimumRadius(BuildingData);
	case EPositionInHex::SouthEastEdge:
	case EPositionInHex::NorthWestEdge:
		return SRightDiagonalDiamondHexSelectionWidget::GetMinimumRadius(BuildingData);
	case EPositionInHex::EastEdge:
	case EPositionInHex::WestEdge:
		return SVerticalDiamondHexSelectionWidget::GetMinimumRadius(BuildingData);
	default: return 1; //TODO Error log
	}
}

void SHexGridSelectionWidgetWrapper::RedrawGrid()
{
#define SNewHexSelectionWidget(WidgetType) \
	SAssignNew(CurrentSelectionWidget, WidgetType) \
		.BuildingData(BuildingData) \
		.Radius(Radius) \
		.OnTileSelectionChanged(OnTileSelectionChanged)

	TOptional<TSharedRef<SHexGridSelectionWidget>> NewHexSelectionWidget; //Workaround since TSharedRef can't be null itself
	switch (BuildingData->CenterPositionType)
	{
	case EPositionInHex::Center:
		NewHexSelectionWidget = SNewHexSelectionWidget(SHexagonHexSelectionWidget);
		break;
	case EPositionInHex::NorthEastCorner:
	case EPositionInHex::SouthCorner:
	case EPositionInHex::NorthWestCorner:
		NewHexSelectionWidget = SNewHexSelectionWidget(STriangleHexSelectionWidget);
		break;
	case EPositionInHex::NorthCorner:
	case EPositionInHex::SouthEastCorner:
	case EPositionInHex::SouthWestCorner:
		NewHexSelectionWidget = SNewHexSelectionWidget(SReverseTriangleHexSelectionWidget);
		break;
	case EPositionInHex::NorthEastEdge:
	case EPositionInHex::SouthWestEdge:
		NewHexSelectionWidget = SNewHexSelectionWidget(SLeftDiagonalDiamondHexSelectionWidget);
		break;
	case EPositionInHex::SouthEastEdge:
	case EPositionInHex::NorthWestEdge:
		NewHexSelectionWidget = SNewHexSelectionWidget(SRightDiagonalDiamondHexSelectionWidget);
		break;
	case EPositionInHex::EastEdge:
	case EPositionInHex::WestEdge:
		NewHexSelectionWidget = SNewHexSelectionWidget(SVerticalDiamondHexSelectionWidget);
		break;
	default: return;
	}
	GridBox->SetContent(NewHexSelectionWidget.GetValue());
}
