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

#ifndef __HAVOK_BASE_H__
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"
#endif

/* ---------- constants */

/* ---------- definitions */

class hkClass;

class hkAabb
{
public:
    static hkClass const & staticClass();

#ifndef __HAVOK_BASE_H__
    static inline void * operator new(unsigned int nbytes)
    {
        if (nbytes != sizeof(hkAabb) && hkSingleton<hkError>::getInstance().message(
                hkError::MESSAGE_ASSERT, 0x6c787b7f, "nbytes == sizeof(hkAabb)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Types/Geometry/Aabb/hkAabb.h", 19))
        {
            __debugbreak();
        }
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
        return p;
    }

    static inline void operator delete(void * p)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkAabb));
        }
    }
#endif

    hkAabb();
    hkAabb(hkVector4 const & min, hkVector4 const & max);
    hkAabb & operator=(hkAabb const & other);
    class hkBool isEmpty() const;
#ifndef __HAVOK_BASE_H__
    class hkBool isValid() const;
#endif
    void setEmpty();
    class hkBool contains(hkAabb const & other) const;
    void includeAabb(hkAabb const & other);
    int equals(hkAabb const & other) const;
    void includePoint(hkVector4 const & point);
    void getCenter(hkVector4 & center) const;
    void getHalfExtents(hkVector4 & halfExtents) const;
    int overlaps(hkAabb const & other) const;
    int containsPoint(hkVector4 const & p) const;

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


#ifdef HK_COLLECTION_COLLECTION_AGENT3_INTERNAL
#include "havok/hkbase/hkString.h"
inline void hkAabbUint32::operator=(hkAabbUint32 const & other)
{
    hkString::memCpy16<32>(this, &other);
}
#endif

#endif // __HKAABB_H__


