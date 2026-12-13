#pragma once

#include "Defines.h"

#include "igObject.hpp"
#include "igObjectList.hpp"
#include "igStringRef.hpp"

namespace Core
{
	class igMetaEnum;

	struct fieldProperties
	{
		static const char* sPropertyTypeStrings[];

#if IS_GAME(SKYSF)
		// shift | bits | name               | notes
		//=======|======|====================|====================
		//  Unk  | Unk  | Unk                | Unk
		//  0x06 | 0x01 | _mutable           | looked at igImage2::_lockCount field
		//  Unk  | Unk  | Unk                | Possibly padding
		//  N/A  |  N/A | _implicitAlignment | N/A in Swap Force
		//  0x08 | 0x08 | _requiredAlignment | looked at igStructMetaField::setStructAlignment function
		//  Unk  |  Unk | _itemsCopyMethod   | Possible N/A
		//  Unk  |  Unk | _keysCopyMethod    | Possible N/A
		//  Unk  |  Unk | _hasInvariance     | Possible N/A
		//  Unk  |  Unk | _hasPoolName       | Not checked
		//  0x17 | 0x03 | _isAlikeMethod     | looked at igImage2::_texHandle & _format fields. Ambiguous with _copyMethod
		//  0x1A | 0x03 | _copyMethod        | looked at igImage2::_texHandle & _format fields. Ambiguous with _isAlikeMethod
		//  0x1D | 0x01 | _persistent        | looked at igImage2::_texHandle field
		//  0x1E | 0x02 | _resetMethod       | looked at igImage2::_texHandle & _format fields

// Despite the fact I'm fairly confident in the reset/copy/isAlike method,
// I've marked them as undefined for simplicity
#define PROPERTY_RESET_METHOD_DEFINED       0
#define PROPERTY_PERSISTENT_DEFINED         1
#define PROPERTY_COPY_METHOD_DEFINED        0
#define PROPERTY_IS_ALIKE_METHOD_DEFINED    0
#define PROPERTY_ITEMS_COPY_METHOD_DEFINED  0
#define PROPERTY_KEYS_COPY_METHOD_DEFINED   0
#define PROPERTY_HAS_INVARIANCE_DEFINED     0
#define PROPERTY_HAS_POOL_NAME_DEFINED      0
#define PROPERTY_IMPLICIT_ALIGNMENT_DEFINED 0
#define PROPERTY_REQUIRED_ALIGNMENT_DEFINED 1
#define PROPERTY_MUTABLE_DEFINED            1

		auint32_t _resetMethod : 2;
		auint32_t _persistent : 1;
		auint32_t _copyMethod : 3;
		auint32_t _isAlikeMethod : 3;
		auint32_t : 7;
		auint32_t _requiredAlignment : 8;
		auint32_t : 1;
		auint32_t _mutable : 1;
		auint32_t : 6;
#else
#define PROPERTY_COPY_METHOD_DEFINED        1
#define PROPERTY_RESET_METHOD_DEFINED       1
#define PROPERTY_IS_ALIKE_METHOD_DEFINED    1
#define PROPERTY_ITEMS_COPY_METHOD_DEFINED  1
#define PROPERTY_KEYS_COPY_METHOD_DEFINED   1
#define PROPERTY_REQUIRED_ALIGNMENT_DEFINED 1
#define PROPERTY_PERSISTENT_DEFINED         1
#define PROPERTY_HAS_INVARIANCE_DEFINED     1
#define PROPERTY_HAS_POOL_NAME_DEFINED      1
#define PROPERTY_MUTABLE_DEFINED            1
#define PROPERTY_IMPLICIT_ALIGNMENT_DEFINED 1

		auint32_t _copyMethod : 2;
		auint32_t _resetMethod : 2;
		auint32_t _isAlikeMethod : 2;
		auint32_t _itemsCopyMethod : 2;
		auint32_t _keysCopyMethod : 2;
		auint32_t _requiredAlignment : 8;
		auint32_t _persistent : 1;
		auint32_t _hasInvariance : 1;
		auint32_t _hasPoolName : 1;
		auint32_t _mutable : 1;
		auint32_t _implicitAlignment : 1;
#endif // IS_GAME(SKYSF)
	};




#if !defined(PROPERTY_RESET_METHOD_DEFINED)         \
 || !defined(PROPERTY_PERSISTENT_DEFINED)           \
 || !defined(PROPERTY_COPY_METHOD_DEFINED)          \
 || !defined(PROPERTY_IS_ALIKE_METHOD_DEFINED)      \
 || !defined(PROPERTY_ITEMS_COPY_METHOD_DEFINED)    \
 || !defined(PROPERTY_KEYS_COPY_METHOD_DEFINED)     \
 || !defined(PROPERTY_HAS_INVARIANCE_DEFINED)       \
 || !defined(PROPERTY_HAS_POOL_NAME_DEFINED)        \
 || !defined(PROPERTY_IMPLICIT_ALIGNMENT_DEFINED)   \
 || !defined(PROPERTY_REQUIRED_ALIGNMENT_DEFINED)   \
 || !defined(PROPERTY_MUTABLE_DEFINED)
#error Not all property types are specified
#endif




	class igMetaField : public igObject
	{
	public:
#if TARGET_GAME >= SKYTT_BEGIN
		auint16_t _parentMetaObjectIndex;   //0x08
		aint16_t _typeIndex;                //0x0A
		aint16_t _internalIndex;            //0x0C
		auint16_t _size;                    //0x0E
		auint16_t _offset;                  //0x10
		igObjectList* _attributes;          //0x14
		union
		{
			fieldProperties _properties;
			auint32_t _propertiesBitfield;
		};
	private:
		char* _fieldName;                   //0x1C
	public:
		igMemory<auint8_t> _default;        //0x20
#elif TARGET_GAME >= SKYSF_BEGIN
		aint16_t _parentMetaObjectIndex;    // 0x08
		aint16_t _typeIndex;                // 0x0A
		aint16_t _internalIndex;            // 0x0C
		aint16_t _size;                     // 0x0E
		auint16_t _offset;                  // 0x10
		igObjectList* _attributes;          // 0x14
		union
		{
			fieldProperties _properties;
			auint32_t _propertiesBitfield;
		};
		char* _fieldName;                    // 0x1C
		igMemory<auint8_t> _default;         // 0x20
#else
		union
		{
			fieldProperties _properties;
			auint32_t _propertiesBitfield;
		};
	private:
		char* _fieldName;                   //0x0C
	public:
		auint16_t _offset;                  //0x10
		auint16_t _parentMetaObjectIndex;   //0x12
		aint16_t _typeIndex;                //0x14
		aint16_t _internalIndex;            //0x16
		auint16_t _size;                    //0x18
		igObjectList* _attributes;          //0x1C
		igMemory<auint8_t> _default;        //0x20
#endif // TARGET_GAME >= SKYTT_BEGIN + TARGET_GAME >= SKYSF_BEGIN

		inline const char* getName() const
		{
			asize_t name = reinterpret_cast<asize_t>(_fieldName);
#if TARGET_WII // They use the most significant bit to store something on wii
			name = name | 0x80000000;
#endif // TARGET_WII
			return reinterpret_cast<const char*>(name);
		}

		inline const char* getStringFromMemory(const void* memory, igObject* directory)
		{
			const char* string;

#if TARGET_PPC
			// PowerPC abi moment
			((const char*(*)(const char**, igMetaField*, const void*, igObject*))GetVirtualFunc(_vTable, kVTIndex_getStringFromMemory))(&string, this, memory, directory);
#else
#error "Platform not supported"
#endif // TARGET_PPC

			return string;
		}
		DefineVirtualFunc_0(igMetaField*, getGenericMetaField);
		DefineVirtualFunc_0(auint32_t, computeSize);
		DefineVirtualFunc_1(auint32_t, computePlatformSize, aint32_t, platform);
		DefineVirtualFunc_0(auint32_t, computeRequiredAlignment);
		DefineVirtualFunc_1(auint32_t, computePlatformAlignment, aint32_t, platform);
		DeclareVirtualFunc(getStringFromMemory);
#if TARGET_GAME > SKYSA_END // template parameter was added later
		DefineVirtualFunc_0_c(int, getTemplateParameterCount);
		DefineVirtualFunc_1(igObject*, getTemplateParameter, int, i);
#endif // TARGET_GAME > SKYSA_END
	};

	class igRefMetaField : public igMetaField
	{
	public:
		bool _construct;
		bool _destruct;
		bool _reconstruct;
		bool _refCounted;
	};

	class igMemoryRefMetaField : public igRefMetaField
	{
	public:
		aint32_t _memSize;
		igMetaField* _memType;
		aint32_t _memTypeAlignment;
		igMetaField* _memTypeRef;
		bool _releaseOnCopy;
		bool _releaseOnReset;
	};

	class igMemoryRefHandleMetaField : public igRefMetaField
	{
	public:
		igMetaField* _memType;
	};

	class igObjectRefMetaField : public igRefMetaField
	{
	public:
		igMetaObject* _metaObject;
	};

	class igHandleMetaField : public igRefMetaField
	{
	public:
		igMetaObject* _metaObject;
	};

	class igBitFieldMetaField : public igMetaField
	{
	public:
		auint32_t _shift;
		auint32_t _bits;
		igMetaField* _storageMetaField;
		igMetaField* _assignmentMetaField;
	};

	class igEnumMetaField : public igMetaField
	{
	public:
		igMetaEnum*(*_getMetaEnumFunction)();
	};

	class igPropertyFieldMetaField : public igMetaField
	{
	public:
		void* _setCallbackFunction;
		void* _getCallbackFunction;
		igMetaField* _innerMetaField;
	};

	class igStaticMetaField : public igMetaField
	{
	public:
		igMetaField* _storageMetaField;
		void* _staticPointer;
		igMetaObject* _owner;
	};

	class igCompoundMetaField : public igMetaField
	{
	public:
		igTObjectList<igMetaField>* _fieldList;

		DefineVirtualFunc_0(igCompoundMetaField*, getGenericMetaField)
	};

	class igStructMetaField : public igMetaField
	{
	public:
		auint16_t _typeSize;
		void* _cppConstructor;
		void* _cppDestructor;
	};

	class igVectorMetaField : public igRefMetaField
	{
	public:
		igMetaField* _memType;
		igMetaField* _memTypeRef;
		aint32_t _memTypeAlignment;
		igMetaObject* _elementType;
		aint32_t _initialCapacity;
	};
}