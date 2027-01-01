#pragma once
#ifndef __HKAABB_H__
#define __HKAABB_H__

/* ---------- headers */

#ifndef __HKVECTOR4_H__
#ifdef HK_LIBRARY_BUILD
#include "havok/hkbase/hkVector4.h"
#else
#include "omaha\physics\havok_base.h"
#endif
#endif

/* ---------- constants */

/* ---------- definitions */

class hkClass;

class hkAabb
{
public:
    static hkClass const & staticClass();

    hkAabb();
    hkAabb & operator=(hkAabb const & other);
    class hkBool isEmpty() const;
    void setEmpty();
    class hkBool contains(hkAabb const & other) const;
    void includeAabb(hkAabb const & other);
    int equals(hkAabb const & other) const;
    void includePoint(hkVector4 const & point);
    void getCenter(hkVector4 & center) const;
    void getHalfExtents(hkVector4 & halfExtents) const;

    hkVector4 m_min;
    hkVector4 m_max;
};

struct hkAabbUint32
{
public:
    void operator=(hkAabbUint32 const & other);
    static hkClass const & staticClass();

    __declspec(align(16)) unsigned int m_min[3];
    unsigned char m_expansionMin[3];
    unsigned char m_expansionShift;
    unsigned int m_max[3];
    unsigned char m_expansionMax[3];
    unsigned char m_shapeKeyByte;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKAABB_H__

