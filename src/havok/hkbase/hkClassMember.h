#pragma once
#ifndef __HKCLASSMEMBER_H__
#define __HKCLASSMEMBER_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"

class hkClassMember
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
        TYPE_HALF = 32,
        TYPE_STRINGPTR = 33,
        TYPE_MAX = 34
    };

    enum FlagValues
    {
        FLAGS_NONE = 0,
        ALIGN_8 = 128,
        ALIGN_16 = 256,
        NOT_OWNED = 512,
        SERIALIZE_IGNORED = 1024
    };

    enum DeprecatedFlagValues
    {
        DEPRECATED_SIZE_8 = 8,
        DEPRECATED_ENUM_8 = 8,
        DEPRECATED_SIZE_16 = 16,
        DEPRECATED_ENUM_16 = 16,
        DEPRECATED_SIZE_32 = 32,
        DEPRECATED_ENUM_32 = 32
    };

    struct TypeProperties
    {
        hkEnum<Type, unsigned char> m_type;
        char const * m_name;
        short m_size;
        short m_align;
    };

    static TypeProperties const & getClassMemberTypeProperties(Type type);
    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    char const * getName() const;
    hkClass const * getClass() const;
    int getArrayMemberSize() const;
    Type getArrayType() const;
    hkClassEnum const & getEnumType() const;
    int getEnumValue(void const * value) const;
    int getOffset() const;
    void setOffset(int offset) { m_offset = static_cast<unsigned short>(offset); }
    int getCstyleArraySize() const;
    Type getType() const;
    Type getSubType() const;
    hkBool isNotOwner() const;
    int getTypeName(char * buffer, int size) const;
    hkClassEnum const & getEnumClass() const;
    void setEnumValue(void * ptr, int value) const;
    hkVariant const * getAttribute(char const * name) const;
    static Type getTypeOf(char const * name);
    static Type getSubtypeOf(char const * name);
    int getAlignment() const;
    int getSizeInBytes() const;
    hkFlags<FlagValues, unsigned short> const & getFlags() const;
    void setType(Type type) { m_type = type; }
    void setSubType(Type subtype) { m_subtype = subtype; }
    hkFlags<FlagValues, unsigned short> & getFlags() { return m_flags; }
    hkClass const & getStructClass() const;
    hkBool hasClass() const
    {
        return m_class != HK_NULL;
    }
    hkBool hasEnumClass() const
    {
        return m_enum != HK_NULL;
    }

    char const * m_name;
    hkClass const * m_class;
    hkClassEnum const * m_enum;
    hkEnum<Type, unsigned char> m_type;
    hkEnum<Type, unsigned char> m_subtype;
    short m_cArraySize;
    hkFlags<FlagValues, unsigned short> m_flags;
    unsigned short m_offset;
    hkCustomAttributes const * m_attributes;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCLASSMEMBER_H__

