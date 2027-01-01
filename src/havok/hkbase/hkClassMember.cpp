#define HK_LIBRARY_BUILD
#define __FILE_HAVOK__ HK_FILE
#include "havok/hkbase/hkAttributes.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassEnum.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkStringBuf.h"

#define HK_FILE ".\\Reflection\\hkClassMember.cpp"

static hkClassMember::TypeProperties const ClassMemberProperties[] =
{
    { hkClassMember::TYPE_VOID, "void", -1, -1 },
    { hkClassMember::TYPE_BOOL, "hkBool", 1, 1 },
    { hkClassMember::TYPE_CHAR, "hkChar", 1, 1 },
    { hkClassMember::TYPE_INT8, "hkInt8", 1, 1 },
    { hkClassMember::TYPE_UINT8, "hkUint8", 1, 1 },
    { hkClassMember::TYPE_INT16, "hkInt16", 2, 2 },
    { hkClassMember::TYPE_UINT16, "hkUint16", 2, 2 },
    { hkClassMember::TYPE_INT32, "hkInt32", 4, 4 },
    { hkClassMember::TYPE_UINT32, "hkUint32", 4, 4 },
    { hkClassMember::TYPE_INT64, "hkInt64", 8, 8 },
    { hkClassMember::TYPE_UINT64, "hkUint64", 8, 8 },
    { hkClassMember::TYPE_REAL, "hkReal", 4, 4 },
    { hkClassMember::TYPE_VECTOR4, "hkVector4", 16, 16 },
    { hkClassMember::TYPE_QUATERNION, "hkQuaternion", 16, 16 },
    { hkClassMember::TYPE_MATRIX3, "hkMatrix3", 48, 16 },
    { hkClassMember::TYPE_ROTATION, "hkRotation", 48, 16 },
    { hkClassMember::TYPE_QSTRANSFORM, "hkQsTransform", 48, 16 },
    { hkClassMember::TYPE_MATRIX4, "hkMatrix4", 64, 16 },
    { hkClassMember::TYPE_TRANSFORM, "hkTransform", 64, 16 },
    { hkClassMember::TYPE_ZERO, "hkZero", -1, -1 },
    { hkClassMember::TYPE_POINTER, "hkPointer", 4, 4 },
    { hkClassMember::TYPE_FUNCTIONPOINTER, "hkFunctionPointer", 4, 4 },
    { hkClassMember::TYPE_ARRAY, "hkArray", 12, 4 },
    { hkClassMember::TYPE_INPLACEARRAY, "hkInplaceArray", -1, -1 },
    { hkClassMember::TYPE_ENUM, "hkEnum", -1, -1 },
    { hkClassMember::TYPE_STRUCT, "hkStruct", -1, -1 },
    { hkClassMember::TYPE_SIMPLEARRAY, "hkSimpleArray", 8, 4 },
    { hkClassMember::TYPE_HOMOGENEOUSARRAY, "hkHomogeneousArray", 12, 4 },
    { hkClassMember::TYPE_VARIANT, "hkVariant", 8, 4 },
    { hkClassMember::TYPE_CSTRING, "char*", 4, 4 },
    { hkClassMember::TYPE_ULONG, "hkUlong", 4, 4 },
    { hkClassMember::TYPE_FLAGS, "hkFlags", -1, -1 },
    { hkClassMember::TYPE_HALF, "hkHalf", 2, 2 },
    { hkClassMember::TYPE_STRINGPTR, "hkStringPtr", 4, 4 },
    { hkClassMember::TYPE_MAX, "hkTypeMax", -1, -1 }
};

hkClassMember::TypeProperties const & hkClassMember::getClassMemberTypeProperties(Type type)
{
    return ClassMemberProperties[type];
}

int hkClassMember::getSizeInBytes() const
{
    int nbytes = -1;
    Type t = getType();
    switch (t)
    {
        case TYPE_BOOL:
        case TYPE_CHAR:
        case TYPE_INT8:
        case TYPE_UINT8:
        case TYPE_INT16:
        case TYPE_UINT16:
        case TYPE_INT32:
        case TYPE_UINT32:
        case TYPE_INT64:
        case TYPE_UINT64:
        case TYPE_REAL:
        case TYPE_VECTOR4:
        case TYPE_QUATERNION:
        case TYPE_MATRIX3:
        case TYPE_ROTATION:
        case TYPE_QSTRANSFORM:
        case TYPE_MATRIX4:
        case TYPE_TRANSFORM:
        case TYPE_POINTER:
        case TYPE_FUNCTIONPOINTER:
        case TYPE_ARRAY:
        case TYPE_SIMPLEARRAY:
        case TYPE_HOMOGENEOUSARRAY:
        case TYPE_VARIANT:
        case TYPE_CSTRING:
        case TYPE_ULONG:
        case TYPE_HALF:
        case TYPE_STRINGPTR:
        {
            int count = getCstyleArraySize() ? getCstyleArraySize() : 1;
            nbytes = ClassMemberProperties[t].m_size * count;
            break;
        }
        case TYPE_ENUM:
        case TYPE_FLAGS:
        {
            int count = getCstyleArraySize() ? getCstyleArraySize() : 1;
            nbytes = ClassMemberProperties[getSubType()].m_size * count;
            break;
        }
        case TYPE_STRUCT:
        {
            int count = getCstyleArraySize() ? getCstyleArraySize() : 1;
            nbytes = getStructClass().getObjectSize() * count;
            break;
        }
        default:
#line 180
            HK_ASSERT(0x11db32d6, 0);
    }
#line 183
    HK_ASSERT(0x7741c584, nbytes >= 0);
    return nbytes;
}

hkBool hkClassMember::isNotOwner() const
{
    return m_flags.allAreSet(NOT_OWNED);
}

int hkClassMember::getAlignment() const
{
    Type type = getType();
    int align;
    if (type == TYPE_ENUM || type == TYPE_FLAGS)
        type = getSubType();
    if (type == TYPE_STRUCT)
    {
#line 202
        HK_ASSERT(0x208fe44e, m_class != HK_NULL);
        int maxAlign = 1;
        for (int i = 0; i < m_class->getNumMembers(); ++i)
        {
            if (m_class->getMember(i).getAlignment() > maxAlign)
                maxAlign = m_class->getMember(i).getAlignment();
        }
        align = maxAlign;
    }
    else
    {
        align = ClassMemberProperties[type].m_align;
    }
#line 217
    HK_ASSERT(0x0da493c1, align != -1);
    if (getFlags().anyIsSet(ALIGN_8 | ALIGN_16))
    {
        int forced = getFlags().anyIsSet(ALIGN_16) ? 16 : 8;
        align = forced > align ? forced : align;
    }
    return align;
}

bool isSimpleType(hkClassMember::Type type)
{
    return type >= hkClassMember::TYPE_VOID && (type < hkClassMember::TYPE_POINTER ||
        type == hkClassMember::TYPE_VARIANT || type == hkClassMember::TYPE_ULONG ||
        type == hkClassMember::TYPE_CSTRING || type == hkClassMember::TYPE_HALF ||
        type == hkClassMember::TYPE_STRINGPTR);
}

void getSimpleTypeName(hkClassMember::Type type, int size, hkStringBuf & name)
{
#line 237
    HK_ASSERT(0x22bb9606, isSimpleType(type) || type == hkClassMember::TYPE_HOMOGENEOUSARRAY);
    if (!size)
        name = ClassMemberProperties[type].m_name;
    else
        name.printf("%s[%i]", ClassMemberProperties[type].m_name, size);
}

int hkClassMember::getTypeName(char * buffer, int size) const
{
    Type type = getType();
    char const * className = m_class ? m_class->getName() : "unknown";
    char const * enumName = m_enum ? m_enum->getName() : "unknown";
    hkStringBuf name;
#line 254
    HK_ASSERT(0x2b8fd43f, type >= TYPE_VOID && type < TYPE_MAX);
    if (isSimpleType(type) || type == TYPE_HOMOGENEOUSARRAY)
    {
        getSimpleTypeName(type, m_cArraySize, name);
    }
    else if (type == TYPE_POINTER)
    {
        if (m_class)
            name.printf("struct %s*", m_class->getName());
        else if (getSubType() == TYPE_CHAR)
            name = "char*";
        else
            name = "void*";
    }
    else if (type == TYPE_ARRAY || type == TYPE_SIMPLEARRAY)
    {
        Type atype = getArrayType();
        char const * arrayName = type == TYPE_ARRAY ? "hkArray" : "hkSimpleArray";
#line 278
        HK_ASSERT(0x5f9a3019, type != TYPE_SIMPLEARRAY || (type == TYPE_SIMPLEARRAY && atype != TYPE_STRINGPTR));
        if (isSimpleType(atype))
        {
            name.printf("%s&lt;%s&gt;", arrayName, ClassMemberProperties[atype].m_name);
        }
        else if (atype == TYPE_POINTER)
        {
            if (m_class)
                name.printf("%s&lt;%s*&gt;", arrayName, className);
            else
                name.printf("%s&lt;void*&gt;", arrayName);
        }
        else if (atype == TYPE_STRUCT)
        {
            name.printf("%s&lt;struct %s&gt;", arrayName, className);
        }
        else
        {
#line 300
            HK_ASSERT2(0x3e29dd3b, 0, "Array of unsupported types.");
        }
    }
    else if (type == TYPE_ENUM)
        name.printf("enum %s", enumName);
    else if (type == TYPE_FLAGS)
        name.printf("flags %s", enumName);
    else if (type == TYPE_STRUCT)
    {
        if (!m_cArraySize)
            name.printf("struct %s", className);
        else
            name.printf("struct %s[%i]", className, m_cArraySize);
    }
    else
    {
#line 324
        HK_ASSERT2(0x61775a2e, false, "Unsupported type.");
    }
    hkString::strNcpy(buffer, name.cString(), size);
    return name.getLength();
}

hkClassMember::Type hkClassMember::getArrayType() const
{
#line 335
    HK_ASSERT(0x3dcf4bbd, (getType() == TYPE_ARRAY) || (getType() == TYPE_SIMPLEARRAY) || (getType() == TYPE_POINTER) || (getType() == TYPE_HOMOGENEOUSARRAY));
    return m_subtype;
}

int hkClassMember::getArrayMemberSize() const
{
#line 343
    HK_ASSERT(0x11a02fc6, (getType() == TYPE_ARRAY) || (getType() == TYPE_SIMPLEARRAY) || (getType() == TYPE_HOMOGENEOUSARRAY));
    if (getArrayType() == TYPE_ENUM || getArrayType() == TYPE_FLAGS)
    {
#line 348
        HK_ASSERT2(0x198765e3, 0, "Arrays of enums/flags are not supported yet...");
        return -1;
    }
    else if (getArrayType() != TYPE_STRUCT)
    {
        int sz = ClassMemberProperties[getArrayType()].m_size;
#line 354
        HK_ASSERT(0x51251f5c, sz > 0);
        return sz;
    }
    else
        return getStructClass().getObjectSize();
}

hkClass const & hkClassMember::getStructClass() const
{
    return *m_class;
}

hkClass const * hkClassMember::getClass() const
{
    return m_class;
}

hkClassEnum const & hkClassMember::getEnumClass() const
{
    return *m_enum;
}

int hkClassMember::getCstyleArraySize() const
{
    return m_cArraySize;
}

hkClassEnum const & hkClassMember::getEnumType() const
{
#line 385
    HK_ASSERT(0x709bd5aa, getType() == TYPE_ENUM || getType() == TYPE_FLAGS);
    return *m_enum;
}

int hkClassMember::getEnumValue(void const * ptr) const
{
    int value = 0;
    switch (getSizeInBytes())
    {
        case 1: value = *static_cast<signed char const *>(ptr); break;
        case 2: value = *static_cast<short const *>(ptr); break;
        case 4: value = *static_cast<int const *>(ptr); break;
        default:
#line 397
            HK_ASSERT(0x114dd964, 0);
    }
    return value;
}

void hkClassMember::setEnumValue(void * ptr, int value) const
{
    switch (getSizeInBytes())
    {
        case 1: *static_cast<unsigned char *>(ptr) = static_cast<unsigned char>(value); break;
        case 2: *static_cast<unsigned short *>(ptr) = static_cast<unsigned short>(value); break;
        case 4: *static_cast<int *>(ptr) = value; break;
        default:
#line 409
            HK_ASSERT(0x114dd965, 0);
    }
}

hkVariant const * hkClassMember::getAttribute(char const * name) const
{
    return m_attributes ? m_attributes->getAttribute(name) : HK_NULL;
}

hkClassMember::Type hkClassMember::getTypeOf(char const * name)
{
    if (!hkString::strNcmp(name, "enum ", 5))
        return TYPE_ENUM;
    if (!hkString::strNcmp(name, "flags ", 6))
        return TYPE_FLAGS;
    else if (!hkString::strNcmp(name, "hkArray<", 8))
        return TYPE_ARRAY;
    else if (!hkString::strNcmp(name, "hkSimpleArray<", 14))
        return TYPE_SIMPLEARRAY;
    else if (!hkString::strNcmp(name, "char*", 5))
        return TYPE_CSTRING;
    else if (!hkString::strNcmp(name, "hkStringPtr", 11))
        return TYPE_STRINGPTR;
    else
    {
        char const * star = hkString::strRchr(name, '*');
        if (star && !star[1])
            return TYPE_POINTER;
    }

    hkStringBuf typeName(name);
    if (char const * p = hkString::strChr(name, '['))
        typeName.slice(0, p - name);
    for (int i = 0; i < TYPE_MAX; ++i)
    {
        if (typeName == ClassMemberProperties[i].m_name)
            return static_cast<Type>(i);
    }
    return TYPE_VOID;
}

hkClassMember::Type hkClassMember::getSubtypeOf(char const * name)
{
    if (!hkString::strNcmp(name, "hkArray<", 8))
    {
        hkStringBuf type(name + 8, hkString::strLen(name + 8) - 1);
        return getTypeOf(type.cString());
    }
    if (!hkString::strNcmp(name, "hkSimpleArray<", 14))
    {
        hkStringBuf type(name + 14, hkString::strLen(name + 14) - 1);
        return getTypeOf(type.cString());
    }
    else if (char const * p = hkString::strChr(name, '['))
    {
        char const * q = hkString::strChr(name, ']');
#line 481
        HK_ASSERT(0x638af50c, q != HK_NULL);
        hkStringBuf type(p + 1, q - p - 1);
        return static_cast<Type>(hkString::atoi(type.cString(), 0));
    }
    return TYPE_VOID;
}
