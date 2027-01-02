#pragma once
#ifndef __HKDISPLAYPLANE_H__
#define __HKDISPLAYPLANE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkvisualize/hkDisplayGeometry.h"

class hkDisplayPlane : public hkDisplayGeometry
{
public:
    hkDisplayPlane();
    hkDisplayPlane(hkVector4 const & normal, hkVector4 const & perpToNormal, hkVector4 const & center, hkVector4 const & extents);
    void setParameters(hkVector4 const & normal, hkVector4 const & perpToNormal, hkVector4 const & center, hkVector4 const & extents);
    hkVector4 & getCenter();
    hkVector4 & getNormal();
    hkVector4 & getPerpToNormal();
    hkVector4 & getExtents();
    virtual void getWireframeGeometry(hkArray<hkVector4> & lines);
    virtual void buildGeometry();

protected:
    void createPlanePoints(hkVector4 * points);

    hkVector4 m_normal;
    hkVector4 m_center;
    hkVector4 m_perpToNormal;
    hkVector4 m_extents;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDISPLAYPLANE_H__

