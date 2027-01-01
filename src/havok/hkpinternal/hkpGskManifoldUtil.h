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
        union
        {
            unsigned char m_vert[4];
            unsigned int m_allVerts;
        };
        void zeroVerts();
    };

    hkpGskManifold();
    void init();
    int getTotalSizeInBytes() const;
    unsigned short * getVertexIds();
    unsigned short const * getVertexIds() const;
    unsigned short getVertexId(ContactPoint const & point, int index) const;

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
    hkVector4 const & getVertexA(unsigned int offset) const;
    hkVector4 const & getVertexB(unsigned int offset) const;
};

extern "C" void hkGskManifold_init(hkpGskManifold const &, hkVector4 const &, hkpCdBody const &, hkpCdBody const &, float, hkpGskManifoldWork &);
extern "C" void hkGskManifold_verifyAndGetPoints(hkpGskManifold &, hkpGskManifoldWork const &, int, hkpProcessCollisionOutput &, hkpContactMgr *);

/* ---------- globals */

struct hkGskManifoldConvertOut
{
    hkVector4 m_pointA;
    hkVector4 m_difference;
    hkVector4 m_normal;
};

void hkGskManifold_verify(hkpGskManifold const & manifold);
void hkGskManifold_garbageCollect(hkpGskManifold & manifold);
void hkGskManifold_downshiftVertices(hkpGskManifold & manifold, int oldCount, int newCount);
void hkGskManifold_upShiftVertices(hkpGskManifold & manifold, int oldCount, int newCount);

/* ---------- public code */

#endif // __HKPGSKMANIFOLDUTIL_H__

