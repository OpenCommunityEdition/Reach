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
    int getTotalSizeInBytes() const;
    unsigned short * getVertexIds();
    unsigned short const * getVertexIds() const;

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

#include "havok/hkpcollide/hkpConvexShape.h"
#include "havok/hkpcollide/hkpCdVertex.h"
#include "havok/hkbase/hkMemoryRouter.h"

struct hkpProcessCollisionOutput;

struct hkpGskManifoldWork
{
    hkpCdVertex m_vertices[16];
    hkVector4 m_separatingNormal;
    hkPadSpu<float> m_radiusA;
    hkPadSpu<float> m_radiusB;
    hkPadSpu<float> m_tolerance;
    hkPadSpu<float> m_maxDistanceSquared;
};

extern "C" void hkGskManifold_init(hkpGskManifold const &, hkVector4 const &, hkpCdBody const &, hkpCdBody const &, float, hkpGskManifoldWork &);
extern "C" void hkGskManifold_verifyAndGetPoints(hkpGskManifold &, hkpGskManifoldWork const &, int, hkpProcessCollisionOutput &, hkpContactMgr *);

/* ---------- globals */

/* ---------- public code */

#endif // __HKPGSKMANIFOLDUTIL_H__

