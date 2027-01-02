#pragma once
#ifndef __HKPGSKCACHE_H__
#define __HKPGSKCACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpGskCache
{
public:
    enum GskFlagValues
    {
        FLAG_CYLINDER_A = 1,
        FLAG_CYLINDER_B = 2,
        FLAG_USE_CAPSULE_A = 4,
        FLAG_USE_CAPSULE_B = 8,
        FLAG_CYLINDER_MASK = 15,
        FLAG_CONVEX_LIST_IN_GSK_MODE = 32,
        FLAG_DISABLE_CONTACT_TIM = 16
    };

    void init(class hkpConvexShape const *, class hkpConvexShape const *, class hkTransform const &);
    void initTriangle(hkpConvexShape const *, class hkpTriangleShape const *, hkTransform const &);
    void flip();

    unsigned short m_vertices[4];
    unsigned char m_dimA;
    unsigned char m_dimB;
    unsigned char m_maxDimA : 4;
    unsigned char m_maxDimB : 4;
    unsigned char m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKCACHE_H__

