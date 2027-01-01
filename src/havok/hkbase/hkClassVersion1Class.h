#pragma once
#ifndef __HKCLASSVERSION1CLASS_H__
#define __HKCLASSVERSION1CLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassEnum.h"

extern hkClass const hkClassVersion1Class;
extern hkClass const hkClassVersion2Class;
extern hkClass const hkClassMemberVersion1Class;
extern hkClass const hkClassEnumVersion1Class;

class hkClassMemberVersion1;
class hkClassEnumVersion1;

class hkClassVersion1
{
public:
    static hkInternalClassMember const Members[];

    char const * m_name;
    hkClassVersion1 const * m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    hkClassEnumVersion1 const * m_declaredEnums;
    int m_numDeclaredEnums;
    hkClassMemberVersion1 const * m_declaredMembers;
    int m_numDeclaredMembers;
    bool m_hasVtable;
};

class hkClassVersion2
{
public:
    static hkInternalClassMember const Members[];

    char const * m_name;
    hkClassVersion2 const * m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    hkClassEnumVersion1 const * m_declaredEnums;
    int m_numDeclaredEnums;
    hkClassMemberVersion1 const * m_declaredMembers;
    int m_numDeclaredMembers;
    void const * m_defaults;
};

class hkClassMemberVersion1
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
    hkClassVersion1 const * m_class;
    hkClassEnumVersion1 const * m_enum;
    signed char m_type;
    signed char m_subtype;
    short m_cArraySize;
    unsigned short m_flags;
    unsigned short m_offset;
};

class hkClassEnumVersion1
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
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCLASSVERSION1CLASS_H__

