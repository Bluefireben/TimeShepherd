#include "Construction/Buildings/Housing.h"

UUIData* AHousing::GetInfo() const
{
	const auto UIData = NewObject<UHousingInfo>();
	UIData->Residents = Residents;
	UIData->MaxResidents = MaxResidents;
	UIData->QualityOfLife = QualityOfLife;

	return UIData;
}

UHousingInfo::UHousingInfo(): MaxResidents(0), QualityOfLife(0)
{
}
