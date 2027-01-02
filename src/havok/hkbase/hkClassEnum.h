#pragma once
#ifndef __HKCLASSENUM_H__
#define __HKCLASSENUM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkCustomAttributes;
class hkStreamWriter;
struct hkContainerHeapAllocator;
template<typename T, typename Allocator> class hkArray;
#include "havok/hkbase/hkResult.h"

#include "havok/hkbase/hkClass.h"

class hkClassEnum
{
public:
    enum FlagValues
    {
        FLAGS_NONE = 0
    };

    class Item
    {
    public:
        static hkClass const & staticClass();
        static hkInternalClassMember const Members[];

        char const * getName() const;
        int getValue() const;

        int m_value;
        char const * m_name;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    char const * m_name;
    char const * getName() const;
    int getNumItems() const;
    Item const & getItem(int i) const;
    hkResult decomposeFlags(int flags, hkArray<char const *, hkContainerHeapAllocator> & names, int & remainder) const;
    hkResult getNameOfValue(int value, char const ** name) const;
    hkResult getValueOfName(char const * name, int * value) const;
    unsigned int getSignature() const;
    void writeSignature(hkStreamWriter * stream) const;
    hkVariant const * getAttribute(char const * name) const;
    hkFlags<FlagValues, unsigned int> const & getFlags() const
    {
        return *reinterpret_cast<hkFlags<FlagValues, unsigned int> const *>(&m_flags);
    }

    Item const * m_items;
    int m_numItems;
    hkCustomAttributes const * m_attributes;
    unsigned int m_flags;
};

struct hkInternalClassEnumItem
{
    int value;
    char const * name;
};

struct hkInternalClassEnum
{
    char const * name;
    hkInternalClassEnumItem const * items;
    int numItems;
    hkCustomAttributes const * attributes;
    unsigned int flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKCLASSENUM_H__

