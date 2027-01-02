#pragma once
#ifndef __HKCLASS_H__
#define __HKCLASS_H__

/* ---------- headers */

#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkBaseTypes.h"
#endif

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
class hkStreamWriter;
class hkTypedUnion;
enum hkResult;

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
    static void updateMetadataInplace(hkClass ** classes, int classVersion);
    static hkInternalClassMember const Members[];
    char const * getName() const;
    hkBool isSuperClass(hkClass const & cls) const;
    hkClass * getParent();
    int getInheritanceDepth() const;
    int getNumInterfaces() const;
    hkClass const * getInterface(int index) const;
    hkClass const * getDeclaredInterface(int index) const;
    int getNumEnums() const;
    int getNumDeclaredEnums() const;
    hkClassEnum const & getEnum(int enumIndex) const;
    hkClassEnum const & getDeclaredEnum(int enumIndex) const;
    hkClassEnum const * getEnumByName(char const * name) const;
    hkClassEnum const * getDeclaredEnumByName(char const * name) const;
    hkClassMember const * getDeclaredMemberByName(char const * name) const;
    int getMemberIndexByName(char const * name) const;
    int getDeclaredMemberIndexByName(char const * name) const;
    int getDescribedVersion() const;
    int hasDefault(int memberIndex) const;
    int hasDeclaredDefault(int declaredIndex) const;
    hkResult getDefault(int memberIndex, hkStreamWriter * stream) const;
    hkResult getDefault(int memberIndex, hkTypedUnion & value) const;
    hkResult getDeclaredDefault(int declaredIndex, hkStreamWriter * stream) const;
    hkResult getDeclaredDefault(int declaredIndex, hkTypedUnion & value) const;
    void writeSignature(hkStreamWriter * stream) const;
    hkVariant const * getAttribute(char const * name) const;
    hkFlags<FlagValues, unsigned int> & getFlags();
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
    hkResult retrieveMember(int memberIndex, void const * & data, hkClassMember const * & member) const;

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
#ifdef HK_LIBRARY_BUILD
    hkFlags<FlagValues, unsigned int> m_flags;
#else
    unsigned int m_flags;
#endif
    unsigned int m_describedVersion;
};

class hkTypeInfo
{
public:
    char const * getTypeName() const;
    void const * getVtable() const;

    typedef void (*FinishFunction)(void *, int);
    typedef void (*CleanupFunction)(void *);
    FinishFunction getFinishFunction() const;
    CleanupFunction getCleanupFunction() const;

    hkTypeInfo(char const * name, FinishFunction finish, CleanupFunction cleanup, void const * vtable);

private:
    char const * m_name;
    FinishFunction m_finish;
    CleanupFunction m_cleanup;
    void const * m_vtable;
};

inline char const * hkTypeInfo::getTypeName() const
{
    return m_name;
}

inline hkTypeInfo::FinishFunction hkTypeInfo::getFinishFunction() const
{
    return m_finish;
}

inline void const * hkTypeInfo::getVtable() const
{
    return m_vtable;
}

inline hkTypeInfo::CleanupFunction hkTypeInfo::getCleanupFunction() const
{
    return m_cleanup;
}

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkClassClass;

/* ---------- public code */

#endif // __HKCLASS_H__

