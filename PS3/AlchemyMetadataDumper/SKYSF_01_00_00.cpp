#include "Games.h"

#if TARGET_GAME == SKYSF_01_00_00

#include "Addresses.h"

#define PS3_TOC_BASE 0x1400218
#include "PS3AddressUtils.hpp"

#include "alchemystdint.h"

#include "igMetaField.hpp"
#include "igMetaObject.hpp"
#include "igObjectList.hpp"
#include "igHashTable.hpp"





//=============================================================================
// VTable indexes
//=============================================================================
// __internalObjectBase
const avtindex_t Core::__internalObjectBase::kVTIndex_getMeta            = 0;

// igObject
const avtindex_t Core::igObject::kVTIndex_isAlikeDeep                    = 1;
const avtindex_t Core::igObject::kVTIndex_userAllocateFields             = 2;
const avtindex_t Core::igObject::kVTIndex_userDeallocateFields           = 3;
const avtindex_t Core::igObject::kVTIndex_userCopyDeep                   = 4;
const avtindex_t Core::igObject::kVTIndex_userCopyShallow                = 5;
const avtindex_t Core::igObject::kVTIndex_userInstantiate                = 6;
const avtindex_t Core::igObject::kVTIndex_userRelease                    = 7;
const avtindex_t Core::igObject::kVTIndex_userResetFields                = 8;
const avtindex_t Core::igObject::kVTIndex_preWrite                       = 9;
const avtindex_t Core::igObject::kVTIndex_postWrite                      = 10;
const avtindex_t Core::igObject::kVTIndex_preFileWrite                   = 11;
const avtindex_t Core::igObject::kVTIndex_postFileWrite                  = 12;
const avtindex_t Core::igObject::kVTIndex_postRead                       = 13;
const avtindex_t Core::igObject::kVTIndex_postFileRead                   = 14;
const avtindex_t Core::igObject::kVTIndex_createDataInheritanceInfo      = 15;
const avtindex_t Core::igObject::kVTIndex_readFromStream                 = 16;
const avtindex_t Core::igObject::kVTIndex_readItemFromStream             = 17;
const avtindex_t Core::igObject::kVTIndex_writeItemToStream              = 18;
const avtindex_t Core::igObject::kVTIndex_clean                          = 19;

// igObjectList
const avtindex_t Core::igObjectListVirtuals::kVTIndex_getElementType     = 0x17;

// igMetaField
const avtindex_t Core::igMetaField::kVTIndex_getGenericMetaField         = 0x11; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_computeSize                 = 0x1A; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_computePlatformSize         = 0x1B; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_computeRequiredAlignment    = 0x1E; // Unknown
const avtindex_t Core::igMetaField::kVTIndex_computePlatformAlignment    = 0x1F; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_getStringFromMemory         = 0x40; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_getTemplateParameterCount   = 0x4D; // Confirmed
const avtindex_t Core::igMetaField::kVTIndex_getTemplateParameter        = 0x4E; // Confirmed


// igHashTable
const avtindex_t Core::igHashTableVirtuals::kVTIndex_keyTraitsInvalid    = 0x16; // Unknown
const avtindex_t Core::igHashTableVirtuals::kVTIndex_valueTraitsInvalid  = 0x19; // Unknown





//=============================================================================
// Function definitions
//=============================================================================
// I could not find this in the binary at all, closest I found was
// Core::igObject::isOfType which handles things differently, it's plausible
// this function was inlined somehow, either via LTO or just through it being
// defined in a header.
static bool manual_igMetaObject_isOfType(const Core::igMetaObject* a, const Core::igMetaObject* b)
{
	while (a)
	{
		if (a == b)
		{
			return true;
		}
		a = a->_parent;
	}
	// Nothing found
	return false;
}




//=============================================================================
// Function addresses
//=============================================================================
DefineMethod(0x00c469f8, int,                 __stubs::sprintf,              char*, const char*, ...);
DefineMethod(0x0069e9dc, Core::igMetaObject*, Core::igArkCore_getObjectMeta, igArkCore*, const char*);
DefineMethod(0x006e2a24, int,                 _igReportPrintf,               const char*, ...);

bool (*Core::igMetaObject_isOfType)(const igMetaObject*, const igMetaObject*) = manual_igMetaObject_isOfType;





//=============================================================================
// Global variables
//=============================================================================
static const asize_t Core_ArkCore                     = 0x013fec34;
static const asize_t Core_MetaFieldList               = 0x013fec24;

Core::igArkCore* __internalGetArkCore()
{
	return (*((Core::igArkCore**)Core_ArkCore));
}

Core::igTVector<Core::igMetaField*>* __internalGetMetaFieldList()
{
	return (*(Core::igTVector<Core::igMetaField*>**)Core_MetaFieldList);
}

#endif // TARGET_GAME == SKYSF_01_00_00
