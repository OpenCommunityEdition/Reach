#pragma once
#ifndef __HKCLASSENUM_H__
#define __HKCLASSENUM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkCustomAttributes;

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

        int m_value;
        char const * m_name;
    };

    static hkClass const & staticClass();
    static hkInternalClassMember const Members[];

    char const * m_name;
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

