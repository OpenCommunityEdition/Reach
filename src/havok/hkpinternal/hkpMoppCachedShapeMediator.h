#pragma once
#ifndef __HKPMOPPCACHEDSHAPEMEDIATOR_H__
#define __HKPMOPPCACHEDSHAPEMEDIATOR_H__

/* ---------- headers */

#include "havok/hkbase/hkArrayUtil.h"
#include "havok/hkpinternal/hkpMoppShapeMediator.h"

/* ---------- constants */

/* ---------- definitions */

class hkpConvexShape;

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

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

private:
    void addConvexShape(hkpConvexShape const * shape, unsigned int key, hkpMoppSplittingPlaneDirection const * directions, int numDirections);
    void projectPrimitive(hkpMoppCompilerPrimitive const & primitive, int dirIndex, float * minOut, float * maxOut);

    hkArray<hkpConvexShapeData> m_shapes;
    hkpShapeContainer const * m_container;
    int m_numPrimitives;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCACHEDSHAPEMEDIATOR_H__

