#pragma once
#include "CoreMinimal.h"
#include "Toolkits/AssetEditorToolkit.h"
#include "Wrappers/HexGridSelectionWidgetWrapper.h"
#include "Wrappers/TileDetailsViewWrapper.h"

#include "BuildingAssets/BuildingData.h"

class FBuildingDataEditorToolkit final : public FAssetEditorToolkit
{
public:
	static constexpr uint8 GridWidth = 5;
	static constexpr uint8 GridHeight = 5;

	FBuildingDataEditorToolkit()
	{
	}

	void InitEditor(const TArray<UObject*>& InObjects);
	virtual bool CloseWindow(EAssetEditorCloseReason InCloseReason) override;

	virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;

	virtual FName GetToolkitFName() const override { return "BuildingDataEditor"; }
	virtual FText GetBaseToolkitName() const override { return INVTEXT("Building Data Editor"); }
	virtual FString GetWorldCentricTabPrefix() const override { return "Building Data "; }
	virtual FLinearColor GetWorldCentricTabColorScale() const override { return {}; }

	inline static UBuildingData* BuildingData;

private:
	TSharedPtr<SHexGridSelectionWidgetWrapper> HexGridSelectionWidget;
	TSharedPtr<STileDetailsView> SelectedTileDetailsView;
};
