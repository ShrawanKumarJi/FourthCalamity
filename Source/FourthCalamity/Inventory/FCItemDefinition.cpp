// Copyright Fourth Calamity. All Rights Reserved.

#include "Inventory/FCItemDefinition.h"

FPrimaryAssetId UFCItemDefinition::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("FCItem"), ItemId.IsNone() ? GetFName() : ItemId);
}
