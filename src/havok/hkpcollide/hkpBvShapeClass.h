#pragma once
#ifndef __HKPBVSHAPECLASS_H__
#define __HKPBVSHAPECLASS_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpBvShape : public hkpShape
{
public:
    static hkClass const & staticClass();

    explicit hkpBvShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpBvShape();

    hkpShape const * m_boundingVolumeShape;
    hkpSingleShapeContainer m_childShape;
};

/* ---------- prototypes */

/* ---------- globals */

extern hkClass const hkpShapeClass;
extern hkClass const hkpSingleShapeContainerClass;
extern hkClass const hkpBvShapeClass;
extern hkTypeInfo const hkpBvShapeTypeInfo;

/* ---------- public code */

#endif // __HKPBVSHAPECLASS_H__

