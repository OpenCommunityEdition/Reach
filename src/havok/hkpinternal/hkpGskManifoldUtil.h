#pragma once
#ifndef __HKPGSKMANIFOLDUTIL_H__
#define __HKPGSKMANIFOLDUTIL_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkpContactMgr;
class hkpConstraintOwner;

struct hkpGskManifold
{
    struct ContactPoint
    {
        unsigned char m_dimA;
        unsigned char m_dimB;
        unsigned short m_id;
        unsigned char m_vert[4];
    };

    hkpGskManifold();
    void init();

    unsigned char m_numVertsA;
    unsigned char m_numVertsB;
    unsigned char m_numContactPoints;
    unsigned char m_contactPointFlags;
    ContactPoint m_contactPoints[4];
    unsigned short m_vertexIds[16];
};

extern "C" void hkGskManifold_removePoint(hkpGskManifold & manifold, int index);
extern "C" void hkGskManifold_cleanup(hkpGskManifold & manifold, hkpContactMgr * manager, hkpConstraintOwner & owner);

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKMANIFOLDUTIL_H__

