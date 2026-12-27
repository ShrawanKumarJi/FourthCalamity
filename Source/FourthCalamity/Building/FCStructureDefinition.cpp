// Copyright Fourth Calamity. All Rights Reserved.

#include "Building/FCStructureDefinition.h"
#include "Building/FCBaseStructure.h"

FPrimaryAssetId UFCStructureDefinition::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("FCStructure"), StructureId.IsNone() ? GetFName() : StructureId);
}
