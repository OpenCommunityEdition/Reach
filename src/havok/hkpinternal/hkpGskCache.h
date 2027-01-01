#pragma once
#ifndef __HKPGSKCACHE_H__
#define __HKPGSKCACHE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpGskCache
{
public:
    void init(class hkpConvexShape const *, class hkpConvexShape const *, class hkTransform const &);
    void initTriangle(hkpConvexShape const *, class hkpTriangleShape const *, hkTransform const &);

    unsigned short m_vertices[4];
    signed char m_dimA;
    signed char m_dimB;
    unsigned char m_maxDimA : 4;
    unsigned char m_maxDimB : 4;
    unsigned char m_flags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKCACHE_H__

