#pragma once
#ifndef __HKPCONVEXSHAPE_H__
#define __HKPCONVEXSHAPE_H__

/* ---------- headers */

#include "havok/hkbase/hkClass.h"
#include "havok/hkpcollide/hkpShape.h"
#include "havok/hkpcollide/hkpShapeContainer.h"

/* ---------- constants */

/* ---------- definitions */

class hkpSphereRepShape : public hkpShape
{
public:
    virtual ~hkpSphereRepShape();
};

class hkpConvexShape : public hkpSphereRepShape
{
public:
    enum WeldResult
    {
        WELD_RESULT_REJECT_CONTACT_POINT,
        WELD_RESULT_ACCEPT_CONTACT_POINT_MODIFIED,
        WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED
    };

    static hkInternalClassMember const Members[];

    float m_radius;
};

class hkpConvexTransformShapeBase : public hkpConvexShape
{
public:
    static hkInternalClassMember const Members[];

    hkpSingleShapeContainer m_childShape;
    int m_childShapeSize;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCONVEXSHAPE_H__

