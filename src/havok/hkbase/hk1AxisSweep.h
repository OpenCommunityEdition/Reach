#pragma once
#ifndef __HK1AXISSWEEP_H__
#define __HK1AXISSWEEP_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkMemoryRouter.h"

class hkAabb;
typedef unsigned int hkUint32;

struct hkKeyPair
{
    hkUint32 m_keyA;
    hkUint32 m_keyB;
};

class hk1AxisSweep
{
public:
    struct AabbInt
    {
        void set(hkAabb const & aabb, int key);
        void setEndMarker() { m_min[0] = hkUint32(-1); }
        hkUint32 const & getKey() const;
        hkUint32 & getKey();
        void operator=(AabbInt const & other);
        static hkUint32 yzDisjoint(AabbInt const & a, AabbInt const & b);

        hkUint32 m_min[4];
        hkUint32 m_max[4];
    };

    static int collide(AabbInt const * pa, int numA, AabbInt const * pb, int numB,
        hkKeyPair * __restrict pairs, int maxPairs, hkPadSpu<int> & skipped);
    static int collide(AabbInt const * pa, int numA, hkKeyPair * __restrict pairs, int maxPairs, hkPadSpu<int> & skipped);
    static void sortAabbs(AabbInt * aabbs, int count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HK1AXISSWEEP_H__

