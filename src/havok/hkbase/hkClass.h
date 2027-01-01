#pragma once
#ifndef __HKCLASS_H__
#define __HKCLASS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename Enum, typename Storage> class hkFlags;

#ifndef __HAVOK_BASE_H__
class hkBool;
#endif

template<typename Key, typename Value, typename Allocator> class hkPointerMap;
struct hkContainerHeapAllocator;
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

struct hkVariant
{
    void * m_object;
    hkClass const * m_class;
};

struct hkInternalClassMember
{
    char const * name;
    hkClass const * klass;
    hkClassEnum const * enumeration;
    unsigned char type;
    unsigned char subtype;
    unsigned short arraySize;
    unsigned short flags;
    unsigned short offset;
    hkCustomAttributes const * attributes;
};

class hkClass
{
public:
    hkClassMember const * getMemberByName(char const * name) const;

    enum SignatureFlags
    {
        SIGNATURE_LOCAL = 1
    };

    enum FlagValues
    {
        FLAGS_NONE = 0,
        FLAGS_NOT_SERIALIZABLE = 1
    };

    static hkClass const & staticClass();
    static void updateMetadataInplace(hkClass * klass, hkPointerMap<hkClass const *, int, hkContainerHeapAllocator> & classesDone, int classVersion);
    static hkInternalClassMember const Members[];
    char const * getName() const;
    hkBool isSuperClass(hkClass const & cls) const;
    int getObjectSize() const;
    hkClass const * getParent() const;
    int getNumDeclaredMembers() const;
    hkClassMember const & getDeclaredMember(int index) const;
    hkFlags<FlagValues, unsigned int> const & getFlags() const;
    static void * operator new(unsigned int n, void * storage);
    void setObjectSize(int size);
    int getNumMembers() const;
    hkClassMember & getMember(int index);
    hkClassMember const & getMember(int index) const;
    int getNumDeclaredInterfaces() const;
    hkBool hasVtable() const;
    unsigned int getSignature(int flags = 0) const;

    hkClass(char const * name, hkClass const * parent, int size, hkClass const ** interfaces,
        int numInterfaces, hkClassEnum const * enums, int numEnums,
        hkClassMember const * members, int numMembers, void const * defaults,
        hkCustomAttributes const * attributes, unsigned int flags, unsigned int version);

private:
    char const * m_name;
    hkClass const * m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    hkClassEnum const * m_declaredEnums;
    int m_numDeclaredEnums;
    hkClassMember const * m_declaredMembers;
    int m_numDeclaredMembers;
    void const * m_defaults;
    hkCustomAttributes const * m_attributes;
    unsigned int m_flags;
    unsigned int m_describedVersion;
};

class hkTypeInfo
{
public:
    void const * getVtable() const;

    typedef void (*FinishFunction)(void *, int);
    typedef void (*CleanupFunction)(void *);
    CleanupFunction getCleanupFunction() const;

    hkTypeInfo(char const * name, FinishFunction finish, CleanupFunction cleanup, void const * vtable);

private:
    char const * m_name;
    FinishFunction m_finish;
    CleanupFunction m_cleanup;
    void const * m_vtable;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkClassClass;

/* ---------- public code */

#endif // __HKCLASS_H__

