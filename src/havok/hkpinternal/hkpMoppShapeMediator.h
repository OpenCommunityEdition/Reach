#pragma once
#ifndef __HKPMOPPSHAPEMEDIATOR_H__
#define __HKPMOPPSHAPEMEDIATOR_H__

/* ---------- headers */

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

struct hkpMoppSplittingPlaneDirection;

struct hkpMoppCompilerPrimitive
{
    hkpShapeKey m_id;
    unsigned int m_property;
    float m_min;
    float m_max;
    int m_splittingIndex;
};

class hkpMoppMediator : public hkReferencedObject
{
public:
    virtual ~hkpMoppMediator() {}
    virtual void setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int) = 0;
    virtual int getNumPrimitives() = 0;
    virtual void getPrimitives(hkpMoppCompilerPrimitive *) = 0;
    virtual void projectPrimitives(const hkVector4 &, int, hkpMoppCompilerPrimitive *, int, float *, float *) = 0;
    virtual void findExtents(const hkVector4 &, int, const hkpMoppCompilerPrimitive *, int, float *, float *) = 0;
    virtual void splitPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4 &, float, int, hkpMoppCompilerPrimitive *) = 0;
    virtual int getPrimitiveProperties(const hkpMoppCompilerPrimitive &, unsigned int properties[]) = 0;
};

class hkpMoppShapeMediator : public hkpMoppMediator
{
public:
    explicit hkpMoppShapeMediator(hkpShapeContainer const * container);
    virtual ~hkpMoppShapeMediator();
    virtual void setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int);
    virtual int getPrimitiveProperties(const hkpMoppCompilerPrimitive &, unsigned int properties[]);
    virtual void projectPrimitives(const hkVector4 &, int, hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual void findExtents(const hkVector4 &, int, const hkpMoppCompilerPrimitive *, int, float *, float *);
    virtual void getPrimitives(hkpMoppCompilerPrimitive *);
    virtual void splitPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4 &, float, int, hkpMoppCompilerPrimitive *);
    virtual int getNumPrimitives();

private:
    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    void projectPrimitive(const hkpMoppCompilerPrimitive &, const hkVector4 &, int, float *, float *);
    hkpShapeContainer const * m_container;
    int m_numPrimitives;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPSHAPEMEDIATOR_H__

