#include "Wrappers/BuildingDataDetailsViewWrapper.h"
#include "Widgets/Input/SButton.h"

void SBuildingDataDetailsViewWrapper::Construct(const FArguments& InArgs)
{
	BuildingData = InArgs._BuildingData;
	OnCenterTypeChange = InArgs._OnCenterTypeChange;
	FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

	FDetailsViewArgs DetailsViewArgs;
	DetailsViewArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea;
	const TSharedRef<IDetailsView> BuildingDataDetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
	BuildingDataDetailsView->SetObjects(TArray<UObject*>{BuildingData});

	TSharedPtr<EPositionInHex> InitialSelection = nullptr;

	for (const auto PositionInHex : TEnumRange<EPositionInHex>())
	{
		const TSharedPtr<EPositionInHex> EnumPtr = MakeShareable(new EPositionInHex(PositionInHex));
		CenterTypeOptions.Add(EnumPtr);
		if (PositionInHex == BuildingData->CenterPositionType)
			InitialSelection = EnumPtr;
	}

	if (InitialSelection == nullptr) //In case the CenterPositionType was uninitialized
	{
		InitialSelection = CenterTypeOptions[0];
	}

	ChildSlot[
		SNew(SGridPanel)
		+ SGridPanel::Slot(0, 0)
		[
			BuildingDataDetailsView
		]
		+ SGridPanel::Slot(0, 1)
		[
		SNew(SComboBox<TSharedPtr<EPositionInHex>>)
			.OptionsSource(&CenterTypeOptions)
			.InitiallySelectedItem(InitialSelection)
			.OnGenerateWidget(this, &SBuildingDataDetailsViewWrapper::OnGenerateComboBoxItem)
			.OnSelectionChanged(this, &SBuildingDataDetailsViewWrapper::OnSelectionChanged)
			[
				SNew(STextBlock)
				.Text(this, &SBuildingDataDetailsViewWrapper::GetCurrentSelectionText)
			]
		]
	];
}

void SBuildingDataDetailsViewWrapper::OnSelectionChanged(const TSharedPtr<EPositionInHex> NewCenterType, const ESelectInfo::Type SelectionType)
{
	BuildingData->CenterPositionType = *NewCenterType;
	OnCenterTypeChange.Execute();
}

TSharedRef<SWidget> SBuildingDataDetailsViewWrapper::OnGenerateComboBoxItem(const TSharedPtr<EPositionInHex> Option)
{
	return SNew(STextBlock)
		.Text(UEnum::GetDisplayValueAsText(*Option));
}

FText SBuildingDataDetailsViewWrapper::GetCurrentSelectionText() const
{
	return UEnum::GetDisplayValueAsText(BuildingData->CenterPositionType);
}
