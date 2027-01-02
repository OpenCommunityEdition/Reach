#pragma once
#ifndef __HKDATAOBJECT_H__
#define __HKDATAOBJECT_H__

/* ---------- headers */
#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkbase/hkNew.h"


/* ---------- constants */

/* ---------- definitions */
class hkDataWorld;
class hkDataClass;
class hkDataArray;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkVector4;
class hkQuaternion;
class hkMatrix3;
class hkRotation;
class hkQsTransform;
class hkMatrix4;
class hkTransform;

class hkDataObject
{
public:
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Data/hkDataObject.h"
#line 30
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObject)
#pragma pop_macro("__FILE_HAVOK__")

    enum Type
    {
        TYPE_BYTE = 1,
        TYPE_INT = 2,
        TYPE_REAL = 3,
        TYPE_VEC_4 = 4,
        TYPE_VEC_8 = 5,
        TYPE_VEC_12 = 6,
        TYPE_VEC_16 = 7,
        TYPE_OBJECT = 8,
        TYPE_STRUCT = 9,
        TYPE_CSTRING = 10,
        TYPE_BASIC_MASK = 15,
        TYPE_ARRAY = 16,
        TYPE_TUPLE = 32,
        TYPE_VOID = 0
    };

    static int getNumRealsFromType(Type type);

    struct Handle
    {
        void const * p0;
        void const * p1;
    };

    class Value
    {
    public:
        Type getType() const;
        int asInt() const;
        hkDataArray asArray() const;
        float const * asVec(int size) const;
        hkVector4 const & asVector4() const { return *reinterpret_cast<hkVector4 const *>(asVec(4)); }
        hkQuaternion const & asQuaternion() const { return *reinterpret_cast<hkQuaternion const *>(asVec(4)); }
        hkMatrix3 const & asMatrix3() const { return *reinterpret_cast<hkMatrix3 const *>(asVec(12)); }
        hkRotation const & asRotation() const { return *reinterpret_cast<hkRotation const *>(asVec(12)); }
        hkQsTransform const & asQsTransform() const { return *reinterpret_cast<hkQsTransform const *>(asVec(12)); }
        hkMatrix4 const & asMatrix4() const { return *reinterpret_cast<hkMatrix4 const *>(asVec(16)); }
        hkTransform const & asTransform() const { return *reinterpret_cast<hkTransform const *>(asVec(16)); }
        char const * asString() const;
        hkDataObject asObject() const;
        float asReal() const;

        void operator=(Value const & value);
        void operator=(int value);
        void operator=(hkDataObject const & value);
        void operator=(hkDataArray const & value);
        void operator=(__int64 value);
        void operator=(float value);
        void operator=(hkHalf value);
        void operator=(bool value);
        void operator=(char const * value);
        void setVec(float const * value, int size);

        Value(hkDataObjectImpl * impl, char const * name) : m_impl(impl), m_name(name) {}

    private:
        friend class hkDataObjectImpl;
        friend class hkDataObjectNative;
        friend class Reader;
        friend class hkDataObjectDict;
        friend struct StructArrayImplementation;
        hkDataObjectImpl * m_impl;
        char const * m_name;
    };

    hkDataObject(hkDataObjectImpl * impl);
    hkDataObject(hkDataObject const & other);
    ~hkDataObject();
    void operator=(hkDataObject const & other);
    bool operator==(hkDataObject const & other);
    bool operator!=(hkDataObject const & other);
    Handle getHandle() const;
    hkDataClass const getClass() const;
    Value operator[](char const * name);
    Value const operator[](char const * name) const;
    int getMemberIterator() const;
    int isValid(int iterator) const;
    int getNextMember(int iterator) const;
    char const * getMemberName(int iterator) const;
    Value const getMemberValue(int iterator) const;
    int hasMember(char const * name) const;
    int isNull() const;
    hkDataObjectImpl * getImplementation() { return m_impl; }
    hkDataObjectImpl const * getImplementation() const { return m_impl; }

private:
    hkDataObjectImpl * m_impl;
};

class hkDataClass
{
public:
    struct MemberInfo
    {
        MemberInfo() : m_name(HK_NULL), m_owner(HK_NULL), m_type(hkDataObject::TYPE_VOID), m_class(HK_NULL), m_tupleSize(0) {}

        char const * m_name;
        hkDataClassImpl const * m_owner;
        hkDataObject::Type m_type;
        hkDataClassImpl const * m_class;
        union
        {
            int m_tupleSize;
            int m_tupleCount;
        };
    };

    hkDataClass(hkDataClassImpl * impl);
    ~hkDataClass();
    int isNull() const;
    char const * getName() const;
    int getVersion() const;
    hkDataClass getParent() const;
    hkDataWorld const * getWorld() const;
    hkBool isSuperClass(hkDataClass const & other) const;
    int getNumDeclaredMembers() const;
    int getDeclaredMemberIndexByName(char const * name) const;
    void getDeclaredMemberInfo(int index, MemberInfo & info) const;
    void getMemberInfo(int index, MemberInfo & info) const;
    int getNumMembers() const;
    int getMemberIndexByName(char const * name) const;
    void getAllMemberInfo(hkArrayBase<MemberInfo> & minfos) const;
    void getAllDeclaredMemberInfo(hkArrayBase<MemberInfo> & minfos) const;
    hkDataClassImpl const * getImplementation() const { return m_impl; }
    hkDataClassImpl * getImplementation() { return m_impl; }

private:
    hkDataClassImpl * m_impl;
};

class hkDataArray
{
public:
    class Value
    {
    public:
        hkDataObject::Type getType() const;
        float const * asVec(int size) const;
        hkVector4 const & asVector4() const { return *reinterpret_cast<hkVector4 const *>(asVec(4)); }
        hkQuaternion const & asQuaternion() const { return *reinterpret_cast<hkQuaternion const *>(asVec(4)); }
        hkMatrix3 const & asMatrix3() const { return *reinterpret_cast<hkMatrix3 const *>(asVec(12)); }
        hkRotation const & asRotation() const { return *reinterpret_cast<hkRotation const *>(asVec(12)); }
        hkQsTransform const & asQsTransform() const { return *reinterpret_cast<hkQsTransform const *>(asVec(12)); }
        hkMatrix4 const & asMatrix4() const { return *reinterpret_cast<hkMatrix4 const *>(asVec(16)); }
        hkTransform const & asTransform() const { return *reinterpret_cast<hkTransform const *>(asVec(16)); }
        char const * asString() const;
        float asReal() const;
        int asInt() const;
        hkDataObject asObject() const;
        hkDataArray asArray() const;
        void operator=(hkDataObject const & value);
        void operator=(float value);
        void operator=(hkHalf value);
        void setVec(float const * value, int size);
        void operator=(__int64 value);
        void operator=(int value);
        void operator=(char const * value);

    private:
        friend class hkDataArray;
        Value(hkDataArrayImpl * impl, int index) : m_impl(impl), m_index(index) {}

        hkDataArrayImpl * m_impl;
        int m_index;
    };

    hkDataArray(hkDataArrayImpl * impl);
    ~hkDataArray();
    Value operator[](int index);
    Value const operator[](int index) const;
    void clear();
    void setSize(int size);
    void reserve(int capacity);
    int getSize() const;
    hkDataObject::Type getType() const;
    hkDataClass getClass() const;
    void setAll(hkBool const * values, int count);
    void setAll(char const * values, int count);
    void setAll(signed char const * values, int count);
    void setAll(unsigned char const * values, int count);
    void setAll(short const * values, int count);
    void setAll(unsigned short const * values, int count);
    void setAll(int const * values, int count);
    void setAll(unsigned int const * values, int count);
    void setAll(__int64 const * values, int count);
    void setAll(unsigned __int64 const * values, int count);
    void setAll(float const * values, int count);
    void setAll(hkHalf const * values, int count);
    hkDataArray swizzleObjectMember(char const * name) const;
    hkDataArrayImpl * getImplementation() { return m_impl; }

private:
    hkDataArrayImpl * m_impl;
};

class hkDataRefCounted
{
public:
    static void * operator new(unsigned int nbytes);
    static void operator delete(void * p);
    hkDataRefCounted();
    virtual ~hkDataRefCounted();
    void addReference() const;
    void removeReference() const;
    void addExternalReference() const;
    void removeExternalReference() const;
    int getReferenceCount() const { return m_count; }
    int getExternalReferenceCount() const { return m_externalCount; }

private:
    hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual hkDataWorld const * getWorld() const = 0;
    virtual char const * getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl * getParent() const = 0;
    virtual hkBool isSuperClass(hkDataClassImpl const *) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass::MemberInfo &) const = 0;
    virtual int getDeclaredMemberIndexByName(char const *) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int, hkDataClass::MemberInfo &) const = 0;
    virtual int getMemberIndexByName(char const *) const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject::Handle getHandle() const = 0;
    virtual hkDataClassImpl const * getClass() const = 0;
    virtual hkDataObject::Value accessByName(char const *) = 0;
    virtual int hasMember(char const *) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual int isValid(int) const = 0;
    virtual int getNextMember(int) const = 0;
    virtual char const * getMemberName(int) const = 0;
    virtual hkDataObject::Value const getMemberValue(int) const = 0;
    virtual hkDataArrayImpl * asArray(char const *) = 0;
    virtual char const * asString(char const *) = 0;
    virtual __int64 asInt(char const *) = 0;
    virtual hkDataObjectImpl * asObject(char const *) = 0;
    virtual float const * asVec(char const *, int) = 0;
    virtual float asReal(char const *) = 0;
    virtual void assign(char const *, hkDataObject::Value const &) = 0;
    virtual void assign(char const *, hkDataObjectImpl *) = 0;
    virtual void assign(char const *, hkDataArrayImpl *) = 0;
    virtual void assign(char const *, char const *) = 0;
    virtual void assign(char const *, float) = 0;
    virtual void assign(char const *, hkHalf) = 0;
    virtual void assign(char const *, float const *, int) = 0;
    virtual void assign(char const *, __int64) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject::Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;
    virtual int getSize() const = 0;
    virtual hkDataClassImpl const * getClass() const = 0;
    virtual hkDataArrayImpl * swizzleObjectMember(char const *) const;
    virtual float const * asVec(int) const;
    virtual void setVec(int, float const *);
    virtual char const * asString(int) const;
    virtual void setString(int, char const *);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual hkHalf asHalf(int) const;
    virtual void setHalf(int, hkHalf);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual __int64 asInt64(int) const;
    virtual void setInt64(int, __int64);
    virtual hkDataObjectImpl * asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkDataArrayImpl * asArray(int) const;
    virtual void setArray(int, hkDataArrayImpl *);
    virtual void setAll(hkBool const * values, int count);
    virtual void setAll(char const * values, int count);
    virtual void setAll(signed char const * values, int count);
    virtual void setAll(unsigned char const * values, int count);
    virtual void setAll(short const * values, int count);
    virtual void setAll(unsigned short const * values, int count);
    virtual void setAll(int const * values, int count);
    virtual void setAll(unsigned int const * values, int count);
    virtual void setAll(__int64 const * values, int count);
    virtual void setAll(unsigned __int64 const * values, int count);
    virtual void setAll(float const * values, int count);
    virtual void setAll(hkHalf const * values, int count);
    void set(int index, hkDataObject::Value val);
};


class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };

    struct ClassCinfo
    {
        struct Member
        {
            char const * name;
            hkDataObject::Type type;
            int tupleSize;
            char const * className;
        };

        ClassCinfo();
        ~ClassCinfo();
        char const * name;
        int version;
        hkDataClassImpl * parent;
        hkArray<Member> members;
    };

    virtual hkDataClassImpl * newClass(ClassCinfo const & info) = 0;
    virtual hkDataObjectImpl * newObject(hkDataClass const & klass) const = 0;
    virtual hkDataArrayImpl * newArray(hkDataObject & object, hkDataClass::MemberInfo const & member) const = 0;
    virtual hkEnum<DataWorldType, int> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl *> & classes) const = 0;
    virtual hkDataClassImpl * findClass(char const * name) const = 0;
    virtual hkDataObject findObject(hkDataObject::Handle const & handle) const = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline hkDataWorld::ClassCinfo::ClassCinfo()
{
}

inline hkDataWorld::ClassCinfo::~ClassCinfo()
{
}

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Data/hkDataObject.h"
inline int hkDataObject::getNumRealsFromType(hkDataObject::Type mtype)
{
#line 531
    HK_ASSERT(0x47254701, mtype >= hkDataObject::TYPE_VEC_4 && mtype <= hkDataObject::TYPE_VEC_16);
    return (1 + mtype - hkDataObject::TYPE_VEC_4) * 4;
}
#pragma pop_macro("__FILE_HAVOK__")

#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Serialize/Data/hkDataObjectImpl.h"
inline void hkDataArrayImpl::set(int index, hkDataObject::Value val)
{
    if (getType() & hkDataObject::TYPE_TUPLE)
    {
#line 125
        HK_ASSERT(0x132f8fef, val.asArray().getSize() == asArray(index)->getSize());
        setArray(index, val.asArray().getImplementation());
        return;
    }
    switch (getType())
    {
    case hkDataObject::TYPE_BYTE:
    case hkDataObject::TYPE_INT:
        setInt(index, val.asInt());
        break;
    case hkDataObject::TYPE_REAL:
        setReal(index, val.asReal());
        break;
    case hkDataObject::TYPE_VEC_4:
    case hkDataObject::TYPE_VEC_8:
    case hkDataObject::TYPE_VEC_12:
    case hkDataObject::TYPE_VEC_16:
        {
#line 142
            HK_ASSERT(0x75c75cd9, 0);
            setVec(index, val.asVec(0));
            break;
        }
    case hkDataObject::TYPE_OBJECT:
    case hkDataObject::TYPE_STRUCT:
        setObject(index, val.asObject().getImplementation());
        break;
    case hkDataObject::TYPE_CSTRING:
        setString(index, val.asString());
        break;
    default:
#line 153
        HK_ASSERT(0x77ca1cb5, 0);
    }
}
#pragma pop_macro("__FILE_HAVOK__")

#endif // __HKDATAOBJECT_H__

