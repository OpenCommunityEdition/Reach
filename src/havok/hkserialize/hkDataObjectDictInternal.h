#pragma once
#ifdef HK_DATAOBJECTDICT_INTERNAL
class hkDataClassDict;
class hkDataObjectDict;

template<> struct hkIsPodType<hkSerializeMultiMap<hkDataClassDict *, hkDataClassDict *>::Value> : public hkTraitBool<true> {};
template<> struct hkIsPodType<hkSerializeMultiMap<hkDataClassDict *, hkDataObjectDict *>::Value> : public hkTraitBool<true> {};
template<> struct hkIsPodType<hkSerializeMultiMap<hkDataClassDict *, hkDataArrayImpl *>::Value> : public hkTraitBool<true> {};

namespace
{
    struct InternedString
    {
        InternedString() : m_string(HK_NULL) {}
        char const * getString() const { return m_string; }
        int operator==(InternedString const & other) const { return m_string == other.m_string; }

    private:
        InternedString(char const * s) : m_string(s) {}
        friend class hkDataWorldDict::ObjectTracker;
        friend class hkDataObjectDict;
        char const * m_string;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        static void * operator new(unsigned int nbytes)
        {
            HK_ASSERT_OBJECT_SIZE_OK_FUNC(nbytes);
            hkReferencedObject * b = reinterpret_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(nbytes));
            b->m_memSizeAndFlags = static_cast<unsigned short>(nbytes);
            return b;
        }

        static void operator delete(void * p)
        {
            hkReferencedObject * b = reinterpret_cast<hkReferencedObject *>(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags);
        }

        InternedStringRefCounted() : m_string(HK_NULL)
        {
            m_memSizeAndFlags = sizeof(InternedStringRefCounted);
        }
        InternedStringRefCounted(InternedString const & s) : m_string(s.getString()) {}
        char const * getString() const { return m_string; }

        char const * m_string;
    };

    InternedStringRefCounted InternedNullRefCounted;

    struct InternedStringHandle
    {
        InternedStringHandle() { m_stringRef = &InternedNullRefCounted; }
        InternedStringHandle(InternedStringHandle const & other) : m_stringRef(other.m_stringRef) {}
        ~InternedStringHandle() {}
        InternedStringHandle & operator=(InternedStringHandle const & other)
        {
            m_stringRef = other.m_stringRef;
            return *this;
        }
        void clear() { m_stringRef = &InternedNullRefCounted; }
        char const * getString() const { return m_stringRef->getString(); }

        hkRefPtr<InternedStringRefCounted> m_stringRef;
    };

    static hkDataObject::Type typeFromNumReal(int n)
    {
#line 92
        HK_ASSERT(0x53838bda, n>=4 && n<=16 && (n % 4)==0);
        return static_cast<hkDataObject::Type>((static_cast<unsigned int>(n) / 4) - 1 + hkDataObject::TYPE_VEC_4);
    }

    union Union
    {
        __int64 m_int;
        float m_real;
        float * m_vec;
        hkDataObjectImpl * m_object;
        hkDataArrayImpl * m_array;
        char * m_string;

        void clear(hkDataObject::Type t)
        {
            clearArray(t, this, 1);
        }

        static void clearArray(hkDataObject::Type t, Union * u, int n)
        {
            if (t & (hkDataObject::TYPE_ARRAY | hkDataObject::TYPE_TUPLE))
            {
                if (u->m_array)
                {
                    u->m_array->removeReference();
                }
                return;
            }
            switch (t)
            {
            case hkDataObject::TYPE_VOID:
            case hkDataObject::TYPE_BYTE:
            case hkDataObject::TYPE_INT:
            case hkDataObject::TYPE_REAL:
                break;
            case hkDataObject::TYPE_VEC_4:
            case hkDataObject::TYPE_VEC_12:
            case hkDataObject::TYPE_VEC_16:
                for (int i = 0; i < n; ++i)
                {
                    if (u[i].m_vec)
                    {
                        int nr = hkDataObject::getNumRealsFromType(t);
                        hkDeallocateChunk<float>(u[i].m_vec, nr, 6);
                        u[i].m_vec = HK_NULL;
                    }
                }
                break;
            case hkDataObject::TYPE_OBJECT:
            case hkDataObject::TYPE_STRUCT:
                for (int i = 0; i < n; ++i)
                {
                    if (u[i].m_object)
                    {
                        u[i].m_object->removeReference();
                        u[i].m_object = HK_NULL;
                    }
                }
                break;
            case hkDataObject::TYPE_CSTRING:
                for (int i = 0; i < n; ++i)
                {
                    hkString::strFree(u[i].m_string);
                    u[i].m_string = HK_NULL;
                }
                break;
            default:
#line 183
                HK_ASSERT(0x11c59840, 0);
                break;
            }
        }
    };

    static int typesCompatible(hkDataObject::Type memberType, hkDataObject::Type type)
    {
#line 196
        HK_ASSERT(0x2813f9d1, memberType != hkDataObject::TYPE_VOID);
        if (type == hkDataObject::TYPE_VOID)
        {
            return 1;
        }
        int a = memberType;
        int b = type;
        if (a & hkDataObject::TYPE_TUPLE)
        {
            a ^= hkDataObject::TYPE_ARRAY | hkDataObject::TYPE_TUPLE;
        }
        if (b & hkDataObject::TYPE_TUPLE)
        {
            b ^= hkDataObject::TYPE_ARRAY | hkDataObject::TYPE_TUPLE;
        }
        if (a == hkDataObject::TYPE_STRUCT)
        {
            a = hkDataObject::TYPE_OBJECT;
        }
        if (b == hkDataObject::TYPE_STRUCT)
        {
            b = hkDataObject::TYPE_OBJECT;
        }
        if ((a & b) & hkDataObject::TYPE_ARRAY)
        {
            return 1;
        }
        else if (a == b)
        {
            return 1;
        }
        return 0;
    }
}

class hkDataWorldDict::ObjectTracker
{
public:
    static void * operator new(unsigned int nbytes)
    {
#line 239
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkDataWorldDict::ObjectTracker));
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataWorldDict::ObjectTracker));
        }
    }

    ObjectTracker();
    ~ObjectTracker();

    hkDataObjectDict * getTopLevelObject() { return m_topLevelObject; }
    hkDataClassDict * findTrackedClass(char const * name) const;
    void findTrackedClasses(hkArray<hkDataClassImpl *> & classesOut) const;
    void trackObject(hkDataObjectDict * obj);
    void trackStructArray(hkDataArrayImpl * arr);
    void untrackStructArray(hkDataArrayImpl * arr);
    void trackClass(hkDataClassDict * klass);
    void untrackClass(hkDataClassDict * klass);
    void retrackDerivedClass(hkDataClassDict * klass, hkDataClassDict * oldParent);
    void retrackRenamedClass(char const * oldName, char const * newName);
    void retractCastedObject(hkDataObjectDict * obj, hkDataClassDict * newClass);
    void getTrackedStructArrays(hkDataClassDict * klass, int findDerived, hkArray<hkDataArrayImpl *> & arraysOut);
    void getTrackedObjects(char const * className, int findDerived, int findStructArrayElements, hkArray<hkDataObjectImpl *> & objectsOut) const;
    InternedString intern(char const * s);
    InternedStringHandle internClassNameHandle(char const * s);

private:
    void removeClassContent(hkDataClassDict * klass);
    void replaceClassNameInInternHandle(char const * oldName, char const * newName);
    void findTrackedObjectsByBase(char const * name, int findDerived, int findStructArrayElements, hkArray<hkDataObjectImpl *> & objectsOut) const;

public:
    hkStringMap<hkDataClassDict *> m_classes;
    hkSerializeMultiMap<hkDataClassDict *, hkDataClassDict *> m_derivedFromParent;
    hkDataObjectDict * m_topLevelObject;
    hkSerializeMultiMap<hkDataClassDict *, hkDataObjectDict *> m_objectsFromClass;
    hkStringMap<char *> m_internedStrings;
    hkStringMap<InternedStringRefCounted *> m_internedClassNames;
    hkSerializeMultiMap<hkDataClassDict *, hkDataArrayImpl *> m_arraysFromClass;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum
    {
        struct Item
        {
            InternedString m_name;
            int m_value;
        };

        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Enum)
        InternedString m_name;
        hkArray<Item> m_items;
    };

    struct MemberInfo
    {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberInfo)
        MemberInfo() : m_type(hkDataObject::TYPE_VOID)
        {
            m_tupleCount = 0;
            m_value.m_int64 = 0;
        }
        InternedString m_name;
        InternedStringHandle m_typeName;
        union
        {
            unsigned __int64 m_int64;
            int m_int;
        } m_value;
        hkEnum<hkDataObject::Type, int> m_type;
        int m_tupleCount;
    };

    hkDataClassDict(hkDataWorldDict * world, char const * name, int version);
    virtual ~hkDataClassDict();

    virtual hkDataWorldDict * getWorld() const;
    virtual char const * getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl * getParent() const;
    virtual hkBool isSuperClass(hkDataClassImpl const * other) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int memberIndex, hkDataClass::MemberInfo & out) const;
    virtual int getDeclaredMemberIndexByName(char const * name) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int memberIndex, hkDataClass::MemberInfo & out) const;
    virtual int getMemberIndexByName(char const * name) const;

    InternedString intern(char const * s) const;
    InternedStringHandle internClassNameHandle(char const * s) const;
    MemberInfo const * getMemberInfoByName(InternedString name) const;
    MemberInfo const & getMemberInfoByIndex(int memberIndex) const;
    void addMember(InternedString name, hkDataObject::Type type, InternedStringHandle const & typeName, int tupleCount);
    hkResult removeMember(InternedString name);
    void renameMember(InternedString oldName, InternedString newName);
    void setParent(hkDataClassDict * parent);
    void setVersion(int version);
    void selfDestruct();

    static int _findDeclaredMemberByName(InternedString name, hkArray<MemberInfo> & members);

    hkDataWorldDict * m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArray<Enum *> m_enums;
    hkArray<MemberInfo> m_memberInfo;
    hkArray<MemberInfo> m_staticMembers;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        Union m_value;
    };

    struct MemberAccess
    {
        MemberAccess(hkDataClassDict::MemberInfo const * i, int idx) : info(i), index(idx) {}
        hkDataClassDict::MemberInfo const * info;
        int index;
    };

    hkDataObjectDict(hkDataClassDict const * klass);
    virtual ~hkDataObjectDict();

    virtual hkDataObject::Handle getHandle() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual hkDataObject::Value accessByName(char const * name);
    virtual int hasMember(char const * name) const;
    virtual int getMemberIterator() const;
    virtual int isValid(int it) const;
    virtual int getNextMember(int it) const;
    virtual char const * getMemberName(int it) const;
    virtual hkDataObject::Value const getMemberValue(int it) const;
    virtual hkDataArrayImpl * asArray(char const * nameIn);
    virtual char const * asString(char const * nameIn);
    virtual __int64 asInt(char const * nameIn);
    virtual hkDataObjectImpl * asObject(char const * nameIn);
    virtual float const * asVec(char const * nameIn, int n);
    virtual float asReal(char const * nameIn);
    virtual void assign(char const * nameIn, hkDataObject::Value const & value);
    virtual void assign(char const * nameIn, hkDataObjectImpl * value);
    virtual void assign(char const * nameIn, hkDataArrayImpl * value);
    virtual void assign(char const * nameIn, char const * value);
    virtual void assign(char const * nameIn, float value);
    virtual void assign(char const * nameIn, hkHalf value);
    virtual void assign(char const * nameIn, float const * value, int n);
    virtual void assign(char const * nameIn, __int64 value);

    void selfDestruct();
    void clear(int i);
    InternedString intern(char const * s) const;
    int _hasMember(InternedString name) const;
    MemberAccess _readAccess(InternedString name, hkDataObject::Type type);
    MemberAccess _writeAccess(InternedString name, hkDataObject::Type type);
    void renameMember(InternedString oldName, InternedString newName);
    void removeMember(InternedString name);

    hkRefPtr<hkDataClassDict const> m_class;
    hkArray<MemberData> m_members;
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    struct View : public hkDataArrayImpl
    {
        View();
        void init(int baseIndex) { m_baseIndex = baseIndex; }

        virtual hkDataObject::Type getType() const;
        virtual void clear();
        virtual void reserve(int n);
        virtual void setSize(int n);
        virtual int getSize() const;
        virtual hkDataClassImpl const * getClass() const;
        virtual float const * asVec(int index) const;
        virtual void setVec(int index, float const * value);
        virtual char const * asString(int index) const;
        virtual void setString(int index, char const * value);
        virtual float asReal(int index) const;
        virtual void setReal(int index, float value);
        virtual int asInt(int index) const;
        virtual void setInt(int index, int value);
        virtual __int64 asInt64(int index) const;
        virtual void setInt64(int index, __int64 value);
        virtual hkDataObjectImpl * asObject(int index) const;
        virtual void setObject(int index, hkDataObjectImpl * value);
        virtual hkDataArrayImpl * asArray(int index) const;
        virtual void setArray(int index, hkDataArrayImpl * value);
        virtual void setAll(unsigned char const * values, int count);
        virtual void setAll(float const * values, int count);

        ArrayOfTuplesImplementation * m_owner;
        int m_baseIndex;
    };

    ArrayOfTuplesImplementation(hkDataArrayImpl * arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    virtual hkDataObject::Type getType() const;
    virtual void clear();
    virtual void reserve(int n);
    virtual void setSize(int n);
    virtual int getSize() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual hkDataArrayImpl * asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl * value);

    mutable View m_view;
    hkDataArrayImpl * m_impl;
    int m_tupleCount;
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(int nreals);

    virtual hkDataObject::Type getType() const;
    virtual void clear();
    virtual void reserve(int n);
    virtual void setSize(int n);
    virtual int getSize() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual float const * asVec(int index) const;
    virtual void setVec(int index, float const * value);

    hkArray<float> m_reals;
    int m_nreals;
};

template<typename T, int TYPE>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation() {}

    virtual hkDataObject::Type getType() const { return static_cast<hkDataObject::Type>(TYPE); }
    virtual void clear() { m_items.clear(); }
    virtual void reserve(int n) { m_items.reserve(n); }
    virtual void setSize(int n) { m_items.setSize(n, static_cast<T>(0)); }
    virtual int getSize() const { return m_items.getSize(); }
    virtual hkDataClassImpl const * getClass() const { return HK_NULL; }

    hkArray<T> m_items;
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char, hkDataObject::TYPE_BYTE>
{
    ByteArrayImplementation();

    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual void setAll(unsigned char const * values, int count);
};

struct IntArrayImplementation : public BasicArrayImplementation<__int64, hkDataObject::TYPE_INT>
{
    IntArrayImplementation();

    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual __int64 asInt64(int index) const;
    virtual void setInt64(int index, __int64 value);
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
};

struct RealArrayImplementation : public BasicArrayImplementation<float, hkDataObject::TYPE_REAL>
{
    RealArrayImplementation();

    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual void setAll(float const * values, int count);
};

struct CstringArrayImplementation : public BasicArrayImplementation<char *, hkDataObject::TYPE_CSTRING>
{
    CstringArrayImplementation();
    virtual ~CstringArrayImplementation();

    virtual char const * asString(int index) const;
    virtual void setString(int index, char const * value);
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl *, hkDataObject::TYPE_OBJECT>
{
    PointerArrayImplementation(hkDataClassImpl const * klass);
    virtual ~PointerArrayImplementation();

    virtual hkDataClassImpl const * getClass() const;
    virtual hkDataObjectImpl * asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl * value);

    hkRefPtr<hkDataClassImpl const> m_class;
};

struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        InternedString m_name;
        hkDataArrayImpl * m_impl;
    };

    struct Object : public hkDataObjectImpl
    {
        Object(StructArrayImplementation * array, int index);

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
        virtual float const * asVec(char const * name, int n);
        virtual float asReal(char const * name);
        virtual InternedString intern(char const * name) const;
        virtual void selfDestruct();
        virtual hkHalf asHalf(char const * name);
        virtual void assign(char const * name, hkDataObject::Value const & val);
        virtual void assign(char const * name, hkDataObjectImpl * val);
        virtual void assign(char const * name, hkDataArrayImpl * val);
        virtual void assign(char const * name, char const * val);
        virtual void assign(char const * name, float val);
        virtual void assign(char const * name, hkHalf val);
        virtual void assign(char const * name, float const * val, int n);
        virtual void assign(char const * name, __int64 val);
        virtual void assign(char const * name, int val);
        virtual void assign(char const * name, short val);
        virtual void assign(char const * name, signed char val);

        StructArrayImplementation * m_array;
        int m_index;
    };

    StructArrayImplementation(hkDataClassDict const * klass);
    virtual ~StructArrayImplementation();

    virtual hkDataObject::Type getType() const;
    virtual void clear();
    virtual void reserve(int n);
    virtual void setSize(int n);
    virtual int getSize() const;
    virtual hkDataClassImpl const * getClass() const;
    virtual hkDataArrayImpl * swizzleObjectMember(char const * name) const;
    virtual hkDataObjectImpl * asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl * val);

    InternedString intern(char const * s) const;
    int _find(char const * nameIn) const;
    int _find(InternedString nameIn) const;
    int _findOrAdd(char const * nameIn);
    int _findOrAdd(InternedString nameIn);
    int _addMember(hkDataClassDict::MemberInfo const & minfo);
    int addMember(InternedString nameIn);
    void renameMember(InternedString oldName, InternedString newName);
    void removeMember(InternedString name);

    hkArray<MemberData> m_members;
    hkRefPtr<hkDataClassDict const> m_class;
    int m_size;
};

#endif // HK_DATAOBJECTDICT_INTERNAL
