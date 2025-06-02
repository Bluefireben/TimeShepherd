#include "GameUI/GameHUD.h"

   void AGameHUD::RegisterMenu(UUserWidget* Menu) {
	OpenedMenus.Push(Menu);
	Menu->AddToViewport(OpenedMenus.Num() - 1);
}

bool AGameHUD::BringToFront(UUserWidget* Menu) {
	if(!OpenedMenus.Contains(Menu)) return false;
	OpenedMenus.Remove(Menu);
	OpenedMenus.Push(Menu);
	ReorderWidgets();
	return true;
}

bool AGameHUD::Close(UUserWidget* Menu) {
	if(!OpenedMenus.Contains(Menu)) return false;
	OpenedMenus.Remove(Menu);
	Menu->RemoveFromParent();
	return true;
}

bool AGameHUD::CloseMostRecent()
{
	if (OpenedMenus.IsEmpty()) return false;
	OpenedMenus.Pop()->RemoveFromParent();
	return true;
}

void AGameHUD::ReorderWidgets()
{
	//TODO can't use uint in for loop, wth
	for (int32 x = 0; x < OpenedMenus.Num(); x++) {
		const auto CurWidget = OpenedMenus[x];
		CurWidget->RemoveFromParent();
		CurWidget->AddToViewport(x);
	}
}
