#pragma once
#ifndef __HKPMOPPCACHEDSHAPEMEDIATOR_H__
#define __HKPMOPPCACHEDSHAPEMEDIATOR_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpinternal/hkpMoppShapeMediator.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCachedShapeMediator : public hkpMoppMediator
{
public:
    struct hkpConvexShapeData;

    explicit hkpMoppCachedShapeMediator(hkpShapeContainer const * container);
    virtual ~hkpMoppCachedShapeMediator();
    virtual void setSplittingPlaneDirections(hkpMoppSplittingPlaneDirection const *, int);
    virtual int getPrimitiveProperties(hkpMoppCompilerPrimitive const &, unsigned int properties[]);
    virtual void projectPrimitives(hkVector4 const &, int, hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual void findExtents(hkVector4 const &, int, hkpMoppCompilerPrimitive const *, int, float *, float *);
    virtual void getPrimitives(hkpMoppCompilerPrimitive *);
    virtual void splitPrimitive(hkpMoppCompilerPrimitive const &, hkVector4 const &, float, int, hkpMoppCompilerPrimitive *);
    virtual int getNumPrimitives();

private:
    hkArray<hkpConvexShapeData> m_shapes;
    hkpShapeContainer const * m_container;
    int m_numPrimitives;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCACHEDSHAPEMEDIATOR_H__

