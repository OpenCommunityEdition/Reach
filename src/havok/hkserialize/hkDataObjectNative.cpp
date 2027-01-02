/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#define HK_DATA_OBJECT_NATIVE_INTERNAL
#include "havok/hkserialize/hkDataObjectNative.h"

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkDefaultClassNameRegistry.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkRadixSort.h"
#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkTypeInfoRegistry.h"
#include "havok/hkbase/hkVtableClassRegistry.h"
#include "havok/hkserialize/hkBuiltinTypeRegistry.h"
#include "havok/hkserialize/hkDataObject.h"
#include "havok/hkserialize/hkDataObjectUtil.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Data\\Native\\hkDataObjectNative.cpp"

/* ---------- definitions */

/* ---------- prototypes */

static hkClass const * findMostDerivedClass(void const * object, hkVtableClassRegistry const * vtable, hkClassNameRegistry const * reg);
static hkVariant getVariantWithMostDerivedClass(hkClass const * klass, void const * object, hkVtableClassRegistry const * vtable, hkClassNameRegistry const * reg);
static hkDataObjectImpl * hkNativeDataObjectImplCreate(hkVariant & v, hkDataWorldNative const * world);

/* ---------- globals */

static char const * s_dataObjectTypeAttr = "hk.DataObjectType";

/* ---------- public code */

static hkVariant getVariantWithMostDerivedClass(hkClass const * klass, void const * object, hkVtableClassRegistry const * vtable, hkClassNameRegistry const * reg)
{
#line 40
    HK_ASSERT(0x1b908859, vtable);
    hkVariant v = { HK_NULL, HK_NULL };
    if (klass && object)
    {
        if (klass->hasVtable())
        {
            hkClass const * derivedClass = findMostDerivedClass(object, vtable, reg);
            if (derivedClass)
            {
                v.m_class = derivedClass;
                v.m_object = const_cast<void *>(object);
            }
            else
            {
#line 56
                HK_WARN(0x3476d70f, "Could not find the most derived class for virtual object " << klass->getName() << " at " << object << ". The object is replaced with HK_NULL.");
                return v;
            }
        }
        else
        {
            v.m_class = klass;
            v.m_object = const_cast<void *>(object);
        }
    }
    return v;
}

static hkClass const * findMostDerivedClass(void const * object, hkVtableClassRegistry const * vtable, hkClassNameRegistry const * reg)
{
    hkClass const * k = vtable->getClassFromVirtualInstance(object);
    if (k)
    {
        k = reg->getClassByName(k->getName());
    }
    return k;
}

hkDataClassNative::hkDataClassNative(hkClass const * k, hkDataWorldNative const * world)
    : m_class(k)
    , m_world(world)
{
#line 77
    HK_ASSERT(0x5a8f1a88, hkUlong(k) > 0x1000);
}

hkDataWorld const * hkDataClassNative::getWorld() const
{
    return m_world;
}

char const * hkDataClassNative::getName() const
{
    return m_class->getName();
}

int hkDataClassNative::getVersion() const
{
    return m_class->getDescribedVersion();
}

hkDataClassImpl * hkDataClassNative::getParent() const
{
    hkClass const * parent = m_class->getParent();
    return parent ? m_world->findClass(parent->getName()) : HK_NULL;
}

hkBool hkDataClassNative::isSuperClass(hkDataClassImpl const * k) const
{
    hkDataClassImpl const * cur = k;
    while (cur)
    {
        if (hkString::strCmp(cur->getName(), getName()) == 0)
        {
            return true;
        }
        cur = cur->getParent();
    }
    return false;
}

int hkDataClassNative::getNumDeclaredMembers() const
{
    return m_class->getNumDeclaredMembers();
}

int hkDataClassNative::getDeclaredMemberIndexByName(char const * name) const
{
    return m_class->getDeclaredMemberIndexByName(name);
}

int hkDataClassNative::getNumMembers() const
{
    return m_class->getNumMembers();
}

int hkDataClassNative::getMemberIndexByName(char const * name) const
{
    return m_class->getMemberIndexByName(name);
}

void hkDataClassNative::getDeclaredMemberInfo(int i, hkDataClass::MemberInfo & info) const
{
    fillMemberInfo(m_class->getDeclaredMember(i), info);
}

void hkDataClassNative::fillMemberInfo(hkClassMember const & member, hkDataClass::MemberInfo & info) const
{
    info.m_name = member.getName();
    info.m_owner = this;
    if (member.getFlags().allAreSet(hkClassMember::SERIALIZE_IGNORED))
    {
        info.m_type = hkDataObject::TYPE_VOID;
        info.m_class = HK_NULL;
        info.m_tupleSize = 0;
        return;
    }
    info.m_type = hkDataObjectUtil::getTypeFromMemberType(member.getType(), member.getSubType(), member.getClass(), member.getCstyleArraySize());
    if (member.getClass())
    {
        hkVariant const * attr = member.getAttribute(s_dataObjectTypeAttr);
        if (attr)
        {
            hkClassMemberAccessor acc(*attr, "typeName");
            info.m_class = m_world->findClass(acc.asCstring());
        }
        else
        {
            info.m_class = m_world->findClass(member.getClass()->getName());
        }
#line 155
        HK_ASSERT(0x4f4811f8, info.m_class);
    }
    else
    {
        info.m_class = HK_NULL;
    }
    info.m_tupleSize = member.getCstyleArraySize();
}

void hkDataClassNative::getMemberInfo(int i, hkDataClass::MemberInfo & info) const
{
    fillMemberInfo(m_class->getMember(i), info);
}

hkDataArrayNative::hkDataArrayNative(hkDataWorldNative const * world, void const * data, int arraySize, int elementStride, hkClassMember::Type nativeType, hkClass const * klass, int numTuples)
    : m_world(world)
    , m_data(data)
    , m_arraySize(arraySize)
    , m_elementStride(elementStride)
    , m_nativeType(nativeType)
    , m_class(klass)
    , m_numTuples(numTuples)
{
#line 191
    HK_ASSERT(0x26fa9216, m_arraySize >= 0);
    hkDataObject::Type dt = hkDataObjectUtil::getTypeFromMemberType(hkClassMember::TYPE_ARRAY, nativeType, klass, numTuples);
#line 193
    HK_ASSERT(0x5248c155, dt >= hkDataObject::TYPE_ARRAY);
    m_type = (dt > hkDataObject::TYPE_ARRAY) ? static_cast<hkDataObject::Type>(dt - hkDataObject::TYPE_ARRAY) : hkDataObject::TYPE_ARRAY;
#line 197
    HK_ASSERT(0x34aa99ea, m_elementStride != -1);
}

hkDataObject::Type hkDataArrayNative::getType() const
{
    return m_type;
}

void hkDataArrayNative::clear()
{
#line 206
    HK_ASSERT(0x251e2aeb, 0);
}

void hkDataArrayNative::reserve(int n)
{
#line 210
    HK_ASSERT(0x389b64bf, 0);
}

void hkDataArrayNative::setSize(int size)
{
#line 214
    HK_ASSERT(0x7c6d9b60, 0);
}

int hkDataArrayNative::getSize() const
{
    return m_arraySize;
}

hkDataClassImpl const * hkDataArrayNative::getClass() const
{
    return m_class ? m_world->findClass(m_class->getName()) : HK_NULL;
}

float const * hkDataArrayNative::asVec(int index) const
{
    return static_cast<float const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
}

char const * hkDataArrayNative::asString(int index) const
{
    char const * ret;
    switch (m_nativeType)
    {
    case hkClassMember::TYPE_CSTRING:
        ret = *static_cast<char const * const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
        break;
    case hkClassMember::TYPE_STRINGPTR:
        ret = static_cast<hkStringPtr const *>(hkAddByteOffsetConst(m_data, index * m_elementStride))->cString();
        break;
    default:
#line 246
        HK_ASSERT2(0x3889159c, false, "Unsupported string type.");
        ret = HK_NULL;
        break;
    }
    return ret;
}

float hkDataArrayNative::asReal(int index) const
{
    float ret;
    switch (m_nativeType)
    {
    case hkClassMember::TYPE_HALF:
        ret = *static_cast<hkHalf const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
        break;
    case hkClassMember::TYPE_REAL:
        ret = *static_cast<float const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
        break;
    default:
#line 269
        HK_ASSERT2(0x5479928a, false, "Unsupported float type.");
        ret = 0.0f;
        break;
    }
    return ret;
}

int hkDataArrayNative::asInt(int index) const
{
    void const * p = hkAddByteOffsetConst(m_data, index * m_elementStride);
    switch (m_nativeType)
    {
    case hkClassMember::TYPE_CHAR:
        return *static_cast<char const *>(p);
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_INT8:
        return *static_cast<signed char const *>(p);
    case hkClassMember::TYPE_UINT8:
        return *static_cast<unsigned char const *>(p);
    case hkClassMember::TYPE_INT16:
        return *static_cast<short const *>(p);
    case hkClassMember::TYPE_UINT16:
        return *static_cast<unsigned short const *>(p);
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
        return *static_cast<int const *>(p);
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
        return static_cast<int>(*static_cast<__int64 const *>(p));
    case hkClassMember::TYPE_ULONG:
        return static_cast<int>(*static_cast<unsigned long const *>(p));
    default:
#line 300
        HK_ASSERT(0x12fa61e0, 0);
        return 0;
    }
}

__int64 hkDataArrayNative::asInt64(int index) const
{
    return *static_cast<__int64 const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
}

hkDataObjectImpl * hkDataArrayNative::asObject(int index) const
{
    hkVariant v = { HK_NULL, HK_NULL };
    switch (m_nativeType)
    {
    case hkClassMember::TYPE_POINTER:
        v = getVariantWithMostDerivedClass(m_class, *static_cast<void const * const *>(hkAddByteOffsetConst(m_data, index * m_elementStride)), m_world->m_vtable, m_world->m_reg);
        break;
    case hkClassMember::TYPE_STRUCT:
        v = getVariantWithMostDerivedClass(m_class, hkAddByteOffsetConst(m_data, index * m_elementStride), m_world->m_vtable, m_world->m_reg);
        break;
    case hkClassMember::TYPE_VARIANT:
        v = *static_cast<hkVariant const *>(hkAddByteOffsetConst(m_data, index * m_elementStride));
        break;
    default:
#line 331
        HK_ASSERT(0x13d40804, 0);
        break;
    }
    return (v.m_object && v.m_class) ? hkNativeDataObjectImplCreate(v, m_world) : HK_NULL;
}

hkDataArrayImpl * hkDataArrayNative::asArray(int index) const
{
    void const * p = hkAddByteOffsetConst(m_data, m_elementStride * index);
    if (m_numTuples)
    {
        int stride = hkClassMember::getClassMemberTypeProperties(m_nativeType).m_size;
#line 344
        HK_ASSERT(0x2d7ae772, stride > 0);
        return new hkDataArrayNative(m_world, p, m_numTuples, stride, m_nativeType, m_class, 0);
    }
    else
    {
        hkClassMemberAccessor::SimpleArray const * arr = static_cast<hkClassMemberAccessor::SimpleArray const *>(p);
        return new hkDataArrayNative(m_world, arr->m_data, arr->m_size, 0, hkClassMember::TYPE_VOID, HK_NULL, 0);
    }
}

hkDataArrayImpl * hkDataArrayNative::swizzleObjectMember(char const * name) const
{
#line 357
    HK_ASSERT(0x2e6fbb77, m_nativeType == hkClassMember::TYPE_STRUCT);
    hkClassMember const * mem = m_class->getMemberByName(name);
    void const * data = hkAddByteOffsetConst(m_data, mem->getOffset());
    hkClassMember::Type type = (mem->getType() == hkClassMember::TYPE_ENUM || mem->getType() == hkClassMember::TYPE_FLAGS)
        ? mem->getSubType()
        : mem->getType();
    return new hkDataArrayNative(m_world, data, m_arraySize, m_elementStride, type, mem->getClass(), mem->getCstyleArraySize());
}

hkDataObjectNative::hkDataObjectNative(hkVariant const & v, hkDataWorldNative const * world)
    : m_object(const_cast<hkVariant &>(v))
    , m_world(world)
{
#line 385
    HK_ASSERT(0x683aef98, m_world);
#line 386
    HK_ASSERT(0x438a6ee7, (!v.m_object && !v.m_class) || (v.m_object && v.m_class));
    if (v.m_class)
    {
        hkDataClassNative const * classFromWorld = static_cast<hkDataClassNative const *>(world->findClass(v.m_class->getName()));
#line 391
        HK_ASSERT(0x777a9c19, classFromWorld && v.m_class == classFromWorld->m_class);
    }
}

hkDataObjectNative::hkDataObjectNative(hkDataObject::Handle const & handle, hkDataWorldNative const * world)
    : m_object(const_cast<void *>(handle.p0), handle.p1 ? static_cast<hkClass const *>(handle.p1) : world->m_vtable->getClassFromVirtualInstance(handle.p0))
    , m_world(world)
{
}

hkDataObject::Handle hkDataObjectNative::getHandle() const
{
    hkDataObject::Handle h;
    h.p0 = m_object.getAddress();
    hkClass const & klass = m_object.getClass();
    h.p1 = klass.hasVtable() ? HK_NULL : &klass;
    return h;
}

hkDataClassImpl const * hkDataObjectNative::getClass() const
{
    hkClass const * klass = &m_object.getClass();
    return klass ? m_world->findClass(klass->getName()) : HK_NULL;
}

hkDataObject::Value hkDataObjectNative::accessByName(char const * name)
{
    hkClassMemberAccessor mem = m_object.member(name);
#line 423
    HK_ASSERT(0x3a641146, mem.isOk());
    return hkDataObject::Value(this, name);
}

int hkDataObjectNative::hasMember(char const * name) const
{
    hkClassMemberAccessor acc = m_object.member(name);
    return acc.isOk();
}

int hkDataObjectNative::getMemberIterator() const
{
    return 0;
}

int hkDataObjectNative::isValid(int it) const
{
    return it < m_object.getClass().getNumMembers() ? 1 : 0;
}

int hkDataObjectNative::getNextMember(int it) const
{
    return it + 1;
}

char const * hkDataObjectNative::getMemberName(int it) const
{
    return m_object.getClass().getMember(it).getName();
}

hkDataObject::Value const hkDataObjectNative::getMemberValue(int it) const
{
    return hkDataObject::Value(const_cast<hkDataObjectNative *>(this), getMemberName(it));
}

hkDataArrayImpl * hkDataObjectNative::asArray(char const * name)
{
    int elementSize;
    hkDataObjectNative::Array arr;
    hkClassMemberAccessor acc = m_object.member(name);
#line 456
    HK_ASSERT(0x1bec7e5b, acc.isOk());
    hkClassMember::Type subType;
    hkClass const * aclass;
    hkClassMember const & member = acc.getClassMember();
    switch (member.getType())
    {
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
        {
            arr = *static_cast<hkDataObjectNative::Array const *>(hkAddByteOffset(acc.getAddress(), 4));
            aclass = *static_cast<hkClass const * const *>(acc.getAddress());
            if (aclass)
            {
                elementSize = aclass->getObjectSize();
                subType = hkClassMember::TYPE_STRUCT;
            }
            else
            {
#line 476
                HK_ASSERT(0x571f1bd9, arr.p == HK_NULL && arr.s == 0);
                elementSize = 0;
                subType = hkClassMember::TYPE_VOID;
            }
            break;
        }
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
        {
            arr = *static_cast<hkDataObjectNative::Array const *>(acc.getAddress());
            aclass = member.getClass();
            subType = member.getSubType();
            elementSize = hkClassMember::getClassMemberTypeProperties(subType).m_size;
            if (subType == hkClassMember::TYPE_VOID)
            {
                return new hkDataArrayNative(m_world, HK_NULL, 0, 0, hkClassMember::TYPE_VOID, HK_NULL, 0);
            }
            if (elementSize == -1)
            {
#line 496
                HK_ASSERT(0x3a225521, subType == hkClassMember::TYPE_STRUCT);
                elementSize = aclass->getObjectSize();
            }
            break;
        }
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_STRUCT:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_HALF:
        {
            arr.p = acc.getAddress();
            arr.s = acc.getClassMember().getCstyleArraySize();
#line 526
            HK_ASSERT(0x2101cb65, arr.s > 0);
            subType = member.getType();
            aclass = member.getClass();
#line 529
            HK_ASSERT(0x3c14d084, (subType != hkClassMember::TYPE_POINTER && subType != hkClassMember::TYPE_STRUCT) || aclass);
            elementSize = (subType == hkClassMember::TYPE_STRUCT) ? aclass->getObjectSize() : hkClassMember::getClassMemberTypeProperties(subType).m_size;
            break;
        }
    default:
#line 535
        HK_ASSERT(0x7a39a4bb, 0);
        arr.p = HK_NULL;
        arr.s = 0;
        aclass = HK_NULL;
        subType = hkClassMember::TYPE_VOID;
        elementSize = 0;
        break;
    }
    return new hkDataArrayNative(m_world, arr.p, arr.s, elementSize, subType, aclass, 0);
}

char const * hkDataObjectNative::asString(char const * name)
{
    char const * res;
    hkClassMemberAccessor acc = m_object.member(name);
    switch (acc.getClassMember().getType())
    {
    case hkClassMember::TYPE_CSTRING:
        res = acc.asCstring();
        break;
    case hkClassMember::TYPE_STRINGPTR:
        res = acc.asStringPtr().cString();
        break;
    default:
#line 563
        HK_ASSERT2(0x4421fb04, false, "Unsupported string type.");
        res = HK_NULL;
        break;
    }
    return res;
}

__int64 hkDataObjectNative::asInt(char const * name)
{
    hkClassMemberAccessor acc = m_object.member(name);
    hkClassMember const & mem = acc.getClassMember();
    hkClassMember::Type type = mem.getType();
retry:
    switch (type)
    {
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
        return acc.asInt8();
    case hkClassMember::TYPE_UINT8:
        return acc.asUint8();
    case hkClassMember::TYPE_INT16:
        return acc.asInt16();
    case hkClassMember::TYPE_UINT16:
        return acc.asUint16();
    case hkClassMember::TYPE_INT32:
        return acc.asInt32();
    case hkClassMember::TYPE_UINT32:
        return acc.asUint32();
    case hkClassMember::TYPE_INT64:
        return acc.asInt64();
    case hkClassMember::TYPE_UINT64:
        return acc.asUint64();
    case hkClassMember::TYPE_ULONG:
        return acc.asUlong();
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
        type = mem.getSubType();
        goto retry;
    default:
#line 602
        HK_ASSERT(0x35d68b15, 0);
        return 0;
    }
}

hkDataObjectImpl * hkDataObjectNative::asObject(char const * name)
{
    hkClassMemberAccessor acc = m_object.member(name);
    hkClassMember const & mem = acc.getClassMember();
    hkVariant v = { HK_NULL, HK_NULL };
    switch (mem.getType())
    {
    case hkClassMember::TYPE_POINTER:
        v = getVariantWithMostDerivedClass(mem.getClass(), acc.asPointer(), m_world->m_vtable, m_world->m_reg);
        break;
    case hkClassMember::TYPE_STRUCT:
        v = getVariantWithMostDerivedClass(mem.getClass(), acc.getAddress(), m_world->m_vtable, m_world->m_reg);
        break;
    case hkClassMember::TYPE_VARIANT:
        v = acc.asVariant();
        break;
    default:
#line 630
        HK_ASSERT(0x4c75f586, 0);
        break;
    }
    return (v.m_object && v.m_class) ? hkNativeDataObjectImplCreate(v, m_world) : HK_NULL;
}

float const * hkDataObjectNative::asVec(char const * name, int nreal)
{
    hkClassMemberAccessor acc = m_object.member(name);
    return static_cast<float const *>(acc.getAddress());
}

float hkDataObjectNative::asReal(char const * name)
{
    float res;
    hkClassMemberAccessor acc = m_object.member(name);
    switch (acc.getClassMember().getType())
    {
    case hkClassMember::TYPE_HALF:
        res = acc.asHalf();
        break;
    case hkClassMember::TYPE_REAL:
        res = acc.asReal();
        break;
    default:
#line 658
        HK_ASSERT2(0x56396e26, false, "Unsupported float type.");
        res = 0.0f;
        break;
    }
    return res;
}

void hkDataObjectNative::assign(char const * name, hkDataObject::Value const & valueIn)
{
#line 667
    HK_ASSERT2(0x793b0262, false, "Not implemented. Assign object to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, hkDataObjectImpl * value)
{
#line 671
    HK_ASSERT2(0x793b0263, false, "Not implemented. Assign object to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, hkDataArrayImpl * value)
{
#line 675
    HK_ASSERT2(0x793b0264, false, "Not implemented. Assign array to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, char const * value)
{
#line 679
    HK_ASSERT2(0x793b0265, false, "Not implemented. Assign string to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, float r)
{
#line 683
    HK_ASSERT2(0x793b0266, false, "Not implemented. Assign hkReal to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, hkHalf r)
{
#line 687
    HK_ASSERT2(0x793b0267, false, "Not implemented. Assign hkHalf to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, float const * r, int nreal)
{
#line 691
    HK_ASSERT2(0x793b0268, false, "Not implemented. Assign vector to 'native' data object member.");
}

void hkDataObjectNative::assign(char const * name, __int64 valueIn)
{
#line 695
    HK_ASSERT2(0x793b0269, false, "Not implemented. Assign hkInt64 to 'native' data object member.");
}

static hkDataObjectImpl * hkNativeDataObjectImplCreate(hkVariant & v, hkDataWorldNative const * world)
{
    if (v.m_class)
    {
        hkDataClassNative const * k = static_cast<hkDataClassNative const *>(world->findClass(v.m_class->getName()));
        if (k)
        {
            v.m_class = k->m_class;
        }
        else
        {
#line 712
            HK_WARN(0x1800473a, "Ignore object at 0x" << v.m_object << ". Class '" << v.m_class->getName() << "' is not registered in the provided hkDataWorldNative.");
            v.m_object = HK_NULL;
            v.m_class = HK_NULL;
        }
    }
    return new hkDataObjectNative(v, world);
}

hkDataWorldNative::hkDataWorldNative()
{
    m_contents.m_class = HK_NULL;
    m_contents.m_object = HK_NULL;
    m_vtable = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getVtableClassRegistry();
    m_reg = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getClassNameRegistry();
}

hkDataWorldNative::~hkDataWorldNative()
{
    for (hkStringMap<hkDataClassNative *>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
    {
        delete m_classes.getValue(it);
    }
}

void hkDataWorldNative::setClassRegistry(hkClassNameRegistry const * r)
{
    m_reg = r;
}

void hkDataWorldNative::setVtableRegistry(hkVtableClassRegistry const * vt)
{
    m_vtable = vt;
}

hkDataObjectImpl * hkDataWorldNative::wrapObject(void * object, hkClass const & klass) const
{
#line 753
    HK_ASSERT(0x225571c0, object);
    hkVariant v = { object, &klass };
    return hkNativeDataObjectImplCreate(v, this);
}

void hkDataWorldNative::setContents(void * object, hkClass const & klass)
{
#line 760
    HK_ASSERT(0x1d5f821a, m_vtable && m_reg);
    m_contents.m_object = object;
    m_contents.m_class = klass.hasVtable()
        ? findMostDerivedClass(object, m_vtable, m_reg)
        : m_reg->getClassByName(klass.getName());
    if (!m_contents.m_class)
    {
#line 765
        HK_WARN(0x1800473b, "Cannot set contents with object at 0x" << object << ". Class '" << klass.getName() << "' is not registered in the hkDataWorldNative. Ignore it.");
        m_contents.m_object = HK_NULL;
    }
}

hkDataClassImpl * hkDataWorldNative::findClass(char const * name) const
{
    hkDataClassNative * c = name ? m_classes.getWithDefault(name, HK_NULL) : HK_NULL;
    if (c)
    {
        return c;
    }
    hkClass const * k = name ? m_reg->getClassByName(name) : HK_NULL;
#line 777
    HK_ASSERT2(0xf0df3423, k, "Cannot find class with name: " << name);
    hkDataClassNative * dc = new hkDataClassNative(k, this);
    m_classes.insert(name, dc);
    return dc;
}

void hkDataWorldNative::findAllClasses(hkArray<hkDataClassImpl *, hkContainerHeapAllocator> & classesOut) const
{
    if (!m_reg)
    {
        return;
    }
    hkArray<hkClass const *> classes;
    m_reg->getClasses(classes);
    for (int i = 0; i < classes.getSize(); ++i)
    {
        if (!classes[i]->getFlags().allAreSet(hkClass::FLAGS_NOT_SERIALIZABLE))
        {
            hkDataClassImpl * c = findClass(classes[i]->getName());
#line 797
            HK_ASSERT(0x4e227ff7, c);
            classesOut.pushBack(c);
        }
    }
}

hkDataObject hkDataWorldNative::findObject(hkDataObject::Handle const & handle) const
{
    return new hkDataObjectNative(handle, this);
}

hkEnum<hkDataWorld::DataWorldType, int> hkDataWorldNative::getType() const
{
    return hkDataWorld::TYPE_NATIVE;
}

hkDataObject hkDataWorldNative::getContents() const
{
    return new hkDataObjectNative(m_contents, this);
}

hkDataObjectImpl * hkDataWorldNative::newObject(hkDataClass const & klass) const
{
#line 820
    HK_ASSERT(0x10ce8c0e, m_reg);
    hkClass const * k = m_reg->getClassByName(klass.getName());
#line 822
    HK_ASSERT(0x2699fdd2, k);
    hkVariant v;
    v.m_object = hkAllocateChunk<char>(k->getObjectSize(), 6);
    v.m_class = k;
    if (v.m_object)
    {
        hkString::memSet(v.m_object, 0, k->getObjectSize());
        hkTypeInfo const * ti = hkSingleton<hkBuiltinTypeRegistry>::getInstance().getLoadedObjectRegistry()->getTypeInfo(klass.getName());
        if (ti)
        {
            hkTypeInfo::FinishFunction fn = ti->getFinishFunction();
            if (fn)
            {
                fn(v.m_object, 0);
            }
        }
    }
    return hkNativeDataObjectImplCreate(v, this);
}

hkDataClassImpl * hkDataWorldNative::newClass(hkDataWorld::ClassCinfo const & cinfo)
{
    return HK_NULL;
}

hkDataArrayImpl * hkDataWorldNative::newArray(hkDataObject & obj, hkDataClass::MemberInfo const & minfo) const
{
#line 847
    HK_ASSERT(0x21724e3f, 0);
    return HK_NULL;
}

/* ---------- private code */
