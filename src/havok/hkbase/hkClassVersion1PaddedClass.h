#pragma once
#ifndef __HKCLASSVERSION1PADDEDCLASS_H__
#define __HKCLASSVERSION1PADDEDCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkClassVersion1PaddedClass;
extern hkClass const hkClassVersion2PaddedClass;
extern hkClass const hkClassMemberVersion1PaddedClass;
extern hkClass const hkClassEnumVersion1PaddedClass;

class hkClassMemberVersion1Padded;
class hkClassEnumVersion1Padded;

class hkClassVersion1Padded
{
public:
    static hkInternalClassMember const Members[];

    char const * m_name;
    hkClassVersion1Padded const * m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    hkClassEnumVersion1Padded const * m_declaredEnums;
    int m_numDeclaredEnums;
    hkClassMemberVersion1Padded const * m_declaredMembers;
    int m_numDeclaredMembers;
    bool m_hasVtable;
    void const * m_customAttributes;
    unsigned int m_flags;
    unsigned int m_describedVersion;
};

class hkClassVersion2Padded
{
public:
    static hkInternalClassMember const Members[];

    char const * m_name;
    hkClassVersion2Padded const * m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    hkClassEnumVersion1Padded const * m_declaredEnums;
    int m_numDeclaredEnums;
    hkClassMemberVersion1Padded const * m_declaredMembers;
    int m_numDeclaredMembers;
    void const * m_defaults;
    void const * m_customAttributes;
    unsigned int m_flags;
    unsigned int m_describedVersion;
};

class hkClassMemberVersion1Padded
{
public:
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10,
        TYPE_REAL = 11,
        TYPE_VECTOR4 = 12,
        TYPE_QUATERNION = 13,
        TYPE_MATRIX3 = 14,
        TYPE_ROTATION = 15,
        TYPE_QSTRANSFORM = 16,
        TYPE_MATRIX4 = 17,
        TYPE_TRANSFORM = 18,
        TYPE_ZERO = 19,
        TYPE_POINTER = 20,
        TYPE_FUNCTIONPOINTER = 21,
        TYPE_ARRAY = 22,
        TYPE_INPLACEARRAY = 23,
        TYPE_ENUM = 24,
        TYPE_STRUCT = 25,
        TYPE_SIMPLEARRAY = 26,
        TYPE_HOMOGENEOUSARRAY = 27,
        TYPE_VARIANT = 28,
        TYPE_CSTRING = 29,
        TYPE_ULONG = 30,
        TYPE_FLAGS = 31,
        TYPE_MAX = 32
    };

    enum Flags
    {
        POINTER_OPTIONAL = 1,
        POINTER_VOIDSTAR = 2,
        ENUM_8 = 8,
        ENUM_16 = 16,
        ENUM_32 = 32,
        ARRAY_RAWDATA = 64
    };

    enum Range
    {
        INVALID = 0,
        DEFAULT = 1,
        ABS_MIN = 2,
        ABS_MAX = 4,
        SOFT_MIN = 8,
        SOFT_MAX = 16,
        RANGE_MAX = 32
    };

    char const * m_name;
    hkClassVersion1Padded const * m_class;
    hkClassEnumVersion1Padded const * m_enum;
    signed char m_type;
    signed char m_subtype;
    short m_cArraySize;
    unsigned short m_flags;
    unsigned short m_offset;
    void const * m_customAttributes;
};

class hkClassEnumVersion1Padded
{
public:
    class Item
    {
    public:
        static hkInternalClassMember const Members[];

        int m_value;
        char const * m_name;
    };

    static hkInternalClassMember const Members[];

    char const * m_name;
    Item const * m_items;
    int m_numItems;
    void const * m_attributes;
    unsigned int m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCLASSVERSION1PADDEDCLASS_H__

