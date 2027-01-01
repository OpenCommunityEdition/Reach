#pragma once
#ifndef __HKCLASSENUM_H__
#define __HKCLASSENUM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkCustomAttributes;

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

