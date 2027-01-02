#pragma once
#ifndef __HKDATAOBJECTNATIVE_H__
#define __HKDATAOBJECTNATIVE_H__

/* ---------- headers */

#include "havok/hkbase/hkBaseTypes.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkRefPtr.h"
#include "havok/hkbase/hkStringMap.h"
#include "havok/hkserialize/hkDataObject.h"

/* ---------- constants */

/* ---------- definitions */

class hkClass;
class hkClassNameRegistry;
class hkVtableClassRegistry;
class hkDataClassNative;

class hkDataWorldNative : public hkDataWorld
{
public:
    hkDataWorldNative();
    virtual ~hkDataWorldNative();

    virtual hkDataObject getContents() const;
    virtual hkDataObjectImpl * newObject(hkDataClass const & klass) const;
    virtual hkDataClassImpl * newClass(hkDataWorld::ClassCinfo const & cinfo);
    virtual hkDataArrayImpl * newArray(hkDataObject & obj, hkDataClass::MemberInfo const & minfo) const;
    virtual hkEnum<hkDataWorld::DataWorldType, int> getType() const;
    virtual void findAllClasses(hkArray<hkDataClassImpl *, hkContainerHeapAllocator> & classesOut) const;
    virtual hkDataClassImpl * findClass(char const * name) const;
    virtual hkDataObject findObject(hkDataObject::Handle const & handle) const;

    hkDataObjectImpl * wrapObject(void * object, hkClass const & klass) const;
    void setContents(void * object, hkClass const & klass);
    void setClassRegistry(hkClassNameRegistry const * r);
    void setVtableRegistry(hkVtableClassRegistry const * vt);

    hkRefPtr<hkClassNameRegistry const> m_reg;
    hkRefPtr<hkVtableClassRegistry const> m_vtable;
    mutable hkStringMap<hkDataClassNative *> m_classes;
    hkVariant m_contents;
};

#ifdef HK_DATA_OBJECT_NATIVE_INTERNAL

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkClassMember.h"
#include "havok/hkbase/hkClassMemberAccessor.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Data/hkDataObjectImpl.h"

inline void * hkDataRefCounted::operator new(unsigned int nbytes)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
    void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    static_cast<hkDataRefCounted *>(p)->m_memSize = static_cast<hkUint16>(nbytes);
    return p;
}

inline void hkDataRefCounted::operator delete(void * p)
{
    hkDataRefCounted * r = static_cast<hkDataRefCounted *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, r->m_memSize);
}

inline hkDataRefCounted::hkDataRefCounted()
    : m_externalCount(0)
    , m_count(0)
{
}

#line 27
inline hkDataRefCounted::~hkDataRefCounted() { HK_ASSERT(0x6ee903de, (m_count&~1)==0); }

#line 91
inline hkDataArrayImpl * hkDataArrayImpl::swizzleObjectMember(char const * name) const { HK_ASSERT(0x4a2c61dc, 0); return HK_NULL; }

#line 96
inline float const * hkDataArrayImpl::asVec(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 96
inline void hkDataArrayImpl::setVec(int index, float const * val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 97
inline char const * hkDataArrayImpl::asString(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 97
inline void hkDataArrayImpl::setString(int index, char const * val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 98
inline float hkDataArrayImpl::asReal(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 98
inline void hkDataArrayImpl::setReal(int index, float val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 99
inline hkHalf hkDataArrayImpl::asHalf(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 99
inline void hkDataArrayImpl::setHalf(int index, hkHalf val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 100
inline int hkDataArrayImpl::asInt(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 100
inline void hkDataArrayImpl::setInt(int index, int val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 101
inline __int64 hkDataArrayImpl::asInt64(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 101
inline void hkDataArrayImpl::setInt64(int index, __int64 val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 102
inline hkDataObjectImpl * hkDataArrayImpl::asObject(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 102
inline void hkDataArrayImpl::setObject(int index, hkDataObjectImpl * val) { HK_ASSERT(0x7cf76c5a, 0); }
#line 103
inline hkDataArrayImpl * hkDataArrayImpl::asArray(int index) const { HK_ASSERT(0x5d74effa, 0); return 0; }
#line 103
inline void hkDataArrayImpl::setArray(int index, hkDataArrayImpl * val) { HK_ASSERT(0x7cf76c5a, 0); }

#line 107
inline void hkDataArrayImpl::setAll(hkBool const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 108
inline void hkDataArrayImpl::setAll(char const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 109
inline void hkDataArrayImpl::setAll(signed char const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 110
inline void hkDataArrayImpl::setAll(unsigned char const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 111
inline void hkDataArrayImpl::setAll(short const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 112
inline void hkDataArrayImpl::setAll(unsigned short const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 113
inline void hkDataArrayImpl::setAll(int const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 114
inline void hkDataArrayImpl::setAll(unsigned int const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 115
inline void hkDataArrayImpl::setAll(__int64 const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 116
inline void hkDataArrayImpl::setAll(unsigned __int64 const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 117
inline void hkDataArrayImpl::setAll(float const *, int n) { HK_ASSERT(0x227cd5bd, 0); }
#line 118
inline void hkDataArrayImpl::setAll(hkHalf const *, int n) { HK_ASSERT(0x227cd5bd, 0); }

#pragma pop_macro("__FILE_HAVOK__")

class hkDataClassNative : public hkDataClassImpl
{
public:
    hkDataClassNative(hkClass const * k, hkDataWorldNative const * world);
    virtual hkDataWorld const * getWorld() const;
    virtual char const * getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl * getParent() const;
    virtual hkBool isSuperClass(hkDataClassImpl const * k) const;
    virtual int getNumDeclaredMembers() const;
    virtual int getDeclaredMemberIndexByName(char const * name) const;
    virtual int getNumMembers() const;
    virtual int getMemberIndexByName(char const * name) const;
    virtual void getDeclaredMemberInfo(int i, hkDataClass::MemberInfo & info) const;
    void fillMemberInfo(hkClassMember const & member, hkDataClass::MemberInfo & info) const;
    virtual void getMemberInfo(int i, hkDataClass::MemberInfo & info) const;

    hkClass const * m_class;
    hkDataWorldNative const * m_world;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    hkDataArrayNative(hkDataWorldNative const * world, void const * data, int arraySize, int elementStride, hkClassMember::Type nativeType, hkClass const * klass, int numTuples);
    virtual hkDataObject::Type getType() const;
    virtual void clear();
    virtual void reserve(int n);
    virtual void setSize(int size);
    virtual int getSize() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual float const * asVec(int index) const;
    virtual char const * asString(int index) const;
    virtual float asReal(int index) const;
    virtual int asInt(int index) const;
    virtual __int64 asInt64(int index) const;
    virtual hkDataObjectImpl * asObject(int index) const;
    virtual hkDataArrayImpl * asArray(int index) const;
    virtual hkDataArrayImpl * swizzleObjectMember(char const * name) const;

    hkDataWorldNative const * m_world;
    void const * m_data;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClass const * m_class;
    hkDataObject::Type m_type;
    int m_numTuples;
};

class hkDataObjectNative : public hkDataObjectImpl
{
public:
    hkDataObjectNative(hkVariant const & v, hkDataWorldNative const * world);
    hkDataObjectNative(hkDataObject::Handle const & handle, hkDataWorldNative const * world);
    struct Array { void * p; int s; };
    virtual hkDataObject::Handle getHandle() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual hkDataObject::Value accessByName(char const * name);
    virtual int hasMember(char const * name) const;
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual char const * getMemberName(int it) const;
    virtual hkDataObject::Value const getMemberValue(int it) const;
    virtual hkDataArrayImpl * asArray(char const * name);
    virtual char const * asString(char const * name);
    virtual __int64 asInt(char const * name);
    virtual hkDataObjectImpl * asObject(char const * name);
    virtual float const * asVec(char const * name, int nreal);
    virtual float asReal(char const * name);
    virtual void assign(char const * name, hkDataObject::Value const & valueIn);
    virtual void assign(char const * name, hkDataObjectImpl * value);
    virtual void assign(char const * name, hkDataArrayImpl * value);
    virtual void assign(char const * name, char const * value);
    virtual void assign(char const * name, float r);
    virtual void assign(char const * name, hkHalf r);
    virtual void assign(char const * name, float const * r, int nreal);
    virtual void assign(char const * name, __int64 valueIn);

    hkClassAccessor m_object;
    hkDataWorldNative const * m_world;
};

#endif // HK_DATA_OBJECT_NATIVE_INTERNAL

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDATAOBJECTNATIVE_H__


