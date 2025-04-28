#pragma once
#include "CoreMinimal.h"
#include "Toolkits/AssetEditorToolkit.h"
#include "Wrappers/HexGridSelectionWidgetWrapper.h"
#include "Wrappers/TileDetailsViewWrapper.h"
#include "BuildingAssets/RoadData.h"

class FRoadDataEditorToolkit final : public FAssetEditorToolkit
{
public:
	FRoadDataEditorToolkit()
	{
	}

	void InitEditor(const TArray<UObject*>& InObjects);
	virtual bool CloseWindow(EAssetEditorCloseReason InCloseReason) override;

	virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;

	virtual FName GetToolkitFName() const override { return "RoadDataEditor"; }
	virtual FText GetBaseToolkitName() const override { return INVTEXT("Road Data Editor"); }
	virtual FString GetWorldCentricTabPrefix() const override { return "Road Data "; }
	virtual FLinearColor GetWorldCentricTabColorScale() const override { return {}; }

	inline static URoadData* RoadData;

private:
	TSharedPtr<SHexGridSelectionWidgetWrapper> HexGridSelectionWidget;
	TSharedPtr<STileDetailsView>  SelectedTileDetailsView;
};
