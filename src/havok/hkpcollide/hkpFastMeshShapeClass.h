#pragma once
#ifndef __HKPFASTMESHSHAPECLASS_H__
#define __HKPFASTMESHSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkVector4.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpMeshShape.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

/* ---------- definitions */

class hkpFastMeshShape : public hkpMeshShape
{
public:
    static hkClass const & staticClass();

    hkpFastMeshShape(float radius, int numBitsForSubpartIndex);
    explicit hkpFastMeshShape(hkFinishLoadedObjectFlag flag)
        : hkpMeshShape(flag)
    {
        if (flag.m_finishing)
        {
            m_type = HK_SHAPE_TRIANGLE_COLLECTION;
        }
    }

    virtual hkpShape const * getChildShape(hkpShapeKey key, hkpShapeBuffer & buffer) const;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpMeshShapeClass;
extern hkClass const hkpFastMeshShapeClass;
extern hkTypeInfo const hkpFastMeshShapeTypeInfo;

/* ---------- public code */

#endif // __HKPFASTMESHSHAPECLASS_H__

