#pragma once
#ifndef __HKRELOCATIONINFO_H__
#define __HKRELOCATIONINFO_H__

/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok\hkbase\hkStringMap.h"

/* ---------- constants */

/* ---------- definitions */

class hkRelocationInfo
{
public:
    static void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkRelocationInfo));
        }
    }

    struct Local
    {
        Local(int fromOffset, int toOffset)
            : m_fromOffset(fromOffset), m_toOffset(toOffset) {}

        int m_fromOffset;
        int m_toOffset;
    };

    struct Global
    {
        Global(int fromOffset, void * toAddress, hkClass const * toClass, int related)
            : m_fromOffset(fromOffset), m_toAddress(toAddress), m_toClass(toClass), m_related(related) {}

        int m_fromOffset;
        void * m_toAddress;
        hkClass const * m_toClass;
        int m_related;
    };

    struct Finish
    {
        Finish(int fromOffset, char const * className)
            : m_fromOffset(fromOffset), m_className(className) {}

        int m_fromOffset;
        char const * m_className;
    };

    struct Import
    {
        Import(int fromOffset, char const * identifier)
            : m_fromOffset(fromOffset), m_identifier(identifier) {}

        int m_fromOffset;
        char const * m_identifier;
    };

    hkRelocationInfo();
    ~hkRelocationInfo();
    void applyLocalAndGlobal(void * buffer);
    void addLocal(int fromOffset, int toOffset);
    void addGlobal(int fromOffset, void * toAddress, hkClass const * toClass, int related);
    void addFinish(int fromOffset, char const * className);
    void addImport(int fromOffset, char const * identifier);
    void clear()
    {
        m_local.clear();
        m_global.clear();
        m_finish.clear();
        m_imports.clear();
    }

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int> * m_pool;
};

template<> struct hkIsPodType<hkRelocationInfo::Local> : hkTraitBool<true> {};
template<> struct hkIsPodType<hkRelocationInfo::Global> : hkTraitBool<true> {};
template<> struct hkIsPodType<hkRelocationInfo::Finish> : hkTraitBool<true> {};
template<> struct hkIsPodType<hkRelocationInfo::Import> : hkTraitBool<true> {};

inline hkRelocationInfo::hkRelocationInfo()
    : m_pool(HK_NULL)
{
}

inline void hkRelocationInfo::addLocal(int fromOffset, int toOffset)
{
    m_local.pushBack(Local(fromOffset, toOffset));
}

inline void hkRelocationInfo::addGlobal(int fromOffset, void * toAddress, hkClass const * toClass, int related)
{
    m_global.pushBack(Global(fromOffset, toAddress, toClass, related));
}

inline void hkRelocationInfo::addFinish(int fromOffset, char const * className)
{
    m_finish.pushBack(Finish(fromOffset, className));
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRELOCATIONINFO_H__
