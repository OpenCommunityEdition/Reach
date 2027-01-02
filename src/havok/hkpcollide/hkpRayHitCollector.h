#pragma once
#ifndef __HKPRAYHITCOLLECTOR_H__
#define __HKPRAYHITCOLLECTOR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpCdBodyClass.h"

struct hkpShapeRayCastCollectorOutput
{
    void reset();
    hkVector4 m_normal;
    float m_hitFraction;
    int m_extraInfo;
    int m_shapeKeyData[2];
};

struct hkpShapeRayCastOutput : public hkpShapeRayCastCollectorOutput
{
    enum { MAX_HIERARCHY_DEPTH = 8 };

    unsigned int m_shapeKeys[MAX_HIERARCHY_DEPTH];
    int m_shapeKeyIndex;

    void reset();
    void changeLevel(int delta);
    hkpShapeRayCastOutput();
    void setKey(unsigned int key);

private:
    void _reset();
};

struct hkpWorldRayCastOutput : public hkpShapeRayCastOutput
{
    hkBool hasHit() const;
    hkpWorldRayCastOutput();
    void reset();
    hkpCollidable const * m_rootCollidable;
};

class hkpRayHitCollector
{
    friend class hkpConvexShape;
    friend class hkpPlaneShape;
    friend class hkpWorldRayCaster;
    friend class hkpAabbTreeCollidableRaycaster;
    friend class hkCpuWorldRayCastCollector;
    friend class hkpAabbPhantom;
public:
    hkpRayHitCollector();
    void reset();
    virtual void addRayHit(hkpCdBody const & cdBody, hkpShapeRayCastCollectorOutput const & hitInfo) = 0;
    virtual ~hkpRayHitCollector();

    static int shapeKeysFromCdBody(unsigned int * keys, int capacity, hkpCdBody const & cdBody);

protected:
    float m_earlyOutHitFraction;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPRAYHITCOLLECTOR_H__

