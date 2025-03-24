#pragma once
#include "BuildingAssets/BuildingData.h"

DECLARE_DELEGATE(FOnCenterTypeChange)

class SBuildingDataDetailsViewWrapper final : public SCompoundWidget
{
	SLATE_BEGIN_ARGS(SBuildingDataDetailsViewWrapper)
		{
		}
		SLATE_ARGUMENT(UBuildingData*, BuildingData)
		SLATE_EVENT(FOnCenterTypeChange, OnCenterTypeChange)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
private:
	UBuildingData* BuildingData = nullptr;
	FOnCenterTypeChange OnCenterTypeChange;
	TArray<TSharedPtr<EPositionInHex>> CenterTypeOptions;

	void OnSelectionChanged(const TSharedPtr<EPositionInHex> NewCenterType, const ESelectInfo::Type SelectionType);
	TSharedRef<SWidget> OnGenerateComboBoxItem(const TSharedPtr<EPositionInHex> Option);
	FText GetCurrentSelectionText() const;
};
