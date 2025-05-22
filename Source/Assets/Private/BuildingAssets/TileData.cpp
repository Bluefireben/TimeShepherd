#include "BuildingAssets/TileData.h"
#include "TileGridInterface.h"
#include "CommonUtil/CustomLogs.h"
#include "GridHex.h"

UTileData::UTileData()
{
	LegalTerrains = {};
	for (auto TerrainType : TEnumRange<ETerrainType>())
	{
		LegalTerrains.Add(TerrainType, true);
	}
	TileType = nullptr;
	Neighbors = { //TODO zero initialize with function call
		nullptr, nullptr, nullptr, nullptr, nullptr, nullptr //6 nullptr entries as placeholder
	};
}

TArray<ETerrainType> UTileData::GetLegalTerrains() const
{
	TArray<ETerrainType> Terrains;
	for (auto [Terrain, IsLegal] : LegalTerrains)
	{
		if (IsLegal) Terrains.Add(Terrain);
	}
	return Terrains;
}

bool UTileData::IsValidPlacement(const AGridHex* GridSquare) const
{
	const bool AllowedSquare = GridSquare->IsEmpty() || OptionalTileDataFlags & AllowedToPlaceOnTiles
		&& Cast<UAllowedTilesToPlaceOnInformation>(OptionalTileData[AllowedToPlaceOnTiles])->
		   AllowedTilesToPlaceOn.Contains(GridSquare->GetTileClass()); //Empty or allowed to place on Tile

	return AllowedSquare && LegalTerrains[GridSquare->GetTerrainType()];
}

void UTileData::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	const FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName == GET_MEMBER_NAME_CHECKED(UTileData, OptionalTileData))
	{
		if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ArrayAdd)
		{
			OnAddKeyToOptionalTileData();
		}
		else if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ArrayRemove)
		{
			OnRemoveKeyFromOptionalTileData();
		}
		else if (PropertyChangedEvent.ChangeType == EPropertyChangeType::ValueSet)
		{
			OnSetKeyOrValueInOptionalTileData();
		}
		CachedOptionalTileData = OptionalTileData;
	}
	UObject::PostEditChangeProperty(PropertyChangedEvent);
}

void UTileData::OnAddKeyToOptionalTileData()
{
	for (auto [Key, Value] : OptionalTileData)
	{
		if (Key == 0) continue;
		if (CachedOptionalTileData.Contains(Key)) continue;
		OptionalTileData[Key] = CreateOptionalTileDataObject(Key);
		OptionalTileDataFlags |= Key;
	}
}

void UTileData::OnRemoveKeyFromOptionalTileData()
{
	for (auto [Key, Value] : CachedOptionalTileData)
	{
		if (Key == 0) continue;
		if (OptionalTileData.Contains(Key)) continue;
		OptionalTileDataFlags &= ~Key;
	}
}

void UTileData::OnSetKeyOrValueInOptionalTileData()
{
	//Can't use OnAddKey because the user could set the key to 0 and we want the object to be set to nullptr accordingly
	for (auto [Key, Value] : OptionalTileData)
	{
		if (CachedOptionalTileData.Contains(Key)) continue;
		OptionalTileData[Key] = CreateOptionalTileDataObject(Key);
		OptionalTileDataFlags |= Key;
	}

	OnRemoveKeyFromOptionalTileData();
}

UOptionalTileData* UTileData::CreateOptionalTileDataObject(const EOptionalTileDataType OptionalTileDataType)
{
	TSubclassOf<UOptionalTileData> OptionalTileDataClass;
	switch (OptionalTileDataType)
	{
	case Uninitialized:
		return nullptr;
	case AllowedToPlaceOnTiles:
		OptionalTileDataClass = UAllowedTilesToPlaceOnInformation::StaticClass();
		break;
	case HasConnection:
		OptionalTileDataClass = UConnectionInformation::StaticClass();
		break;
	default: LOG(LogCycleEditor, Error, "OptionalTileDataType has invalid value: %d", OptionalTileDataType);
	}

	return NewObject<UOptionalTileData>(this, OptionalTileDataClass);
}

void UTileData::ResetOptionalTileDataFlags()
{
	OptionalTileDataFlags = 0;
	for (auto [Key, Value] : OptionalTileData)
	{
		OptionalTileDataFlags |= Key;
	}
}
