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
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;
    };

    struct Global
    {
        int m_fromOffset;
        void * m_toAddress;
        hkClass const * m_toClass;
        int m_related;
    };

    struct Finish
    {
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
    void addImport(int fromOffset, char const * identifier);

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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKRELOCATIONINFO_H__

