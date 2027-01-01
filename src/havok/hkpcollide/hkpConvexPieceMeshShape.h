#pragma once
#ifndef __HKPCONVEXPIECEMESHSHAPE_H__
#define __HKPCONVEXPIECEMESHSHAPE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkpcollide/hkpShapeCollection.h"

class hkpConvexPieceStreamData;

class hkpConvexPieceMeshShape : public hkpShapeCollection
{
public:
    static hkClass const & staticClass();
    static void * operator new(unsigned int size, void * storage) { return storage; }
    static void operator delete(void * memory)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(memory);
        hkMemoryRouter::getInstance().heap().blockFree(memory, object->m_memSizeAndFlags);
    }

    explicit hkpConvexPieceMeshShape(hkFinishLoadedObjectFlag flag)
        : hkpShapeCollection(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_COLLECTION;
        }
    }

    virtual ~hkpConvexPieceMeshShape();
    virtual hkpShapeKey getFirstKey() const;
    virtual hkpShapeKey getNextKey(hkpShapeKey oldKey) const;
    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
    virtual unsigned int getCollisionFilterInfo(hkpShapeKey key) const;
    virtual void getAabbImpl(hkTransform const & transform, float tolerance, hkAabb & bounds) const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;

    static hkInternalClassMember const Members[];

    hkpConvexPieceStreamData const * m_convexPieceStream;
    hkpShapeCollection const * m_displayMesh;
    float m_radius;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXPIECEMESHSHAPE_H__

